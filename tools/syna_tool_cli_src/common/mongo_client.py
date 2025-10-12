from pymongo import MongoClient
from pymongo.errors import ServerSelectionTimeoutError
from pathlib import Path
import json

AVAILIABLE_CHIPS = ['SR110 Rev. B']


class MongoConfig:
    """these creds are valid only for demo - mongodb is a local machine
    """    
    connection_string = "mongodb://root:example@172.20.100.184:8100/"
    dbB0 = "B0_registers"
    dbC0 = "C0_registers"
    collection = "registers_info"
    connectTimeoutMS = 2000


class MongoDbClient:
    def __init__(self):
        self.client = MongoClient(MongoConfig.connection_string, serverSelectionTimeoutMS=MongoConfig.connectTimeoutMS)
        self.dbB0 = self.client.get_database(MongoConfig.dbB0)
        self.dbC0 = self.client.get_database(MongoConfig.dbC0)
        self.collB0 = self.dbB0.get_collection(MongoConfig.collection)
        self.collC0 = self.dbC0.get_collection(MongoConfig.collection)
        self.is_connected()

    def is_connected(self):
        try:
            info = self.client.server_info()
            return True
        except ServerSelectionTimeoutError as e:
            # print('MongoDB is not connected. Registers information not availiable.')
            return False
    
    def get_registers_info_dict(self, chip_type=AVAILIABLE_CHIPS[0]):
        registers_dict = {}
        if chip_type == AVAILIABLE_CHIPS[0]:
            registers_dict = self.collB0.find_one()
        return registers_dict


# insert new object as one big json

# client = MongoClient(MongoConfig.connection_string, serverSelectionTimeoutMS=MongoConfig.connectTimeoutMS)
# db = client.get_database(MongoConfig.db)
# coll = db.get_collection(MongoConfig.collection)
# path_json_file = Path.cwd().joinpath('common', 'regs.json')
# with open(path_json_file, 'rt') as json_file:
#     json_obj = json.load(json_file)
# # print(json_obj)
# coll.insert_one(json_obj)
# # print(client.get_registers_info_dict())
