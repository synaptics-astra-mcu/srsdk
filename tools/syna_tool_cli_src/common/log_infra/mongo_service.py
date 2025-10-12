import threading
import platform
from datetime import datetime, timezone
from pymongo import MongoClient

from common.log_infra.log_config import *
from common.config import *


class ToolNames:
    SynaToolKit = 'SynaToolKit'


class ToolStatRecord:
    def __init__(self, host_name, tool_name, tool_ver, event_type, descr='') -> None:
        self.host_name  = host_name
        self.user_name  = os.getlogin()
        self.tool_name  = tool_name
        self.tool_ver   = tool_ver
        self.event_type = event_type
        self.descr      = descr
        self.date_time  = datetime.now(timezone.utc).strftime("%m/%d/%Y, %H:%M:%S")


class MongoDbService:
    _instance = None
    _lock = threading.Lock()

    def __init__(self):
        self.stats_collection = None
        self.client = MongoClient(MONGO_HOST_IP, serverSelectionTimeoutMS=1500, connectTimeoutMS=5000, connect=True)
        
        try:
            self.db = self.client.get_database(MONGO_DB)
            
            if release_mode:
                self.mongodb_collection = MONGO_COLLECTION
            else:
                self.mongodb_collection = MONGO_DEBUG_COLLECTION
                
            if self.db.list_collection_names().count(self.mongodb_collection) == 0:
                self.db.create_collection(self.mongodb_collection)

            self.stats_collection = self.db.get_collection(self.mongodb_collection)
        except Exception as e:
            print('Mongo DB init failed:' + str(e))

    def __new__(cls):
        if cls._instance is None: 
            with cls._lock:
                if not cls._instance:
                    cls._instance = super().__new__(cls)
        return cls._instance

    def log_event(self, event, descr=''):
        rec = ToolStatRecord(host_name=platform.node(), tool_name=ToolNames.SynaToolKit,
                             tool_ver=syna_toolkit_app_version, event_type=event, descr=descr)
        if self.is_connected():
            try:
                self.insert_new_record(rec)
            except Exception as e:
                print('MongoDB is connected but cannot write to db')
                
    def is_connected(self):
        try:
            self.client.server_info()  # Forces a call.
            if self.stats_collection is None:
                raise Exception('stats_collection not initialized')
            return True
        except Exception as e:
            print('MongoDB is not connected')
            return False

    def insert_new_record(self, record: ToolStatRecord):
        return self.stats_collection.insert_one(record.__dict__)
