import threading
import logging
from logging.config import fileConfig

from common.log_infra.log_config import *


class FileLogger:
    _instance = None
    _lock = threading.Lock()

    def __init__(self, *args, **kwargs):
        # Setup logger
        fileConfig(LOGGER_CONF_FILE)
        self.logger = logging.getLogger(__name__)

    def __new__(cls):
        if cls._instance is None: 
            with cls._lock:
                if not cls._instance:
                    cls._instance = super().__new__(cls)
        return cls._instance
    
    def info2logger(self, message):
        self.logger.info(message)

    def warning2logger(self, message):
        self.logger.warning(message)

    def error2logger(self, message):
        self.logger.error(message)
        