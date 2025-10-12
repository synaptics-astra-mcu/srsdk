from pathlib import Path
import os

ROOT_DIRECTORY          = Path.cwd()

# Logger configurations
LOGGER_CONF_FILE        = 'common/log_infra/log_file_format.conf'
CORE                    = '[0]'
LEVEl_INFO              = '[INFO]'
LEVEl_WARNING           = '[WARNING]'
LEVEl_ERROR             = '[ERROR]'

# mongo db configurations
MONGO_HOST_IP           = "mongodb://root:example@172.20.100.184:8100"  # mongodb_connection_string
MONGO_DB                = "tools_usage_stats"                           # tools_usage_db
MONGO_DEBUG_COLLECTION  = "stats"                                       # tools_usage_collection
MONGO_COLLECTION        = "syna_toolkit"                                # tools_usage_collection

if not os.path.exists(ROOT_DIRECTORY.joinpath('Log')):
    Path(ROOT_DIRECTORY.joinpath('Log')).mkdir(parents=True, exist_ok=True)
