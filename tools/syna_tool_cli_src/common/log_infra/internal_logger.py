from common.log_infra.mongo_service import *
from common.log_infra.file_logger import *


class EventType:        
    SynaToolKit_Run     = 'Run_SynaToolKit'
    SynaToolKit_FW      = 'FW_SynaToolKit'
    SynaToolKit_Rom     = 'Rom_SynaToolKit'
    SynaToolKit_Bcm     = 'Bcm_SynaToolKit'
    SynaLog             = 'SynaLog'
    Error               = 'Error'
    Info                = 'Info'
    Warning             = 'Warning'
    CustomText          = 'CustomText'
    

mongo_client = MongoDbService()
simple_file_logger = FileLogger()


def log_error(event, message):
    simple_file_logger.error2logger(f'{CORE}{LEVEl_ERROR}[{event}] {message}')
    if mongo_client.is_connected():
        mongo_client.log_event(event, message)


def log_warning(event, message):
    simple_file_logger.warning2logger(f'{CORE}{LEVEl_WARNING}[{event}] {message}')
    if mongo_client.is_connected():
        mongo_client.log_event(event, message)


def log_info(event, message):
    simple_file_logger.info2logger(f'{CORE}{LEVEl_INFO}[{event}] {message}')
    if mongo_client.is_connected():
        mongo_client.log_event(event, message)
