# SYNATOOL - host reference for the SR100 product line
# install dependencies
pip install -r requirements.txt

# generate executable for windows:
pyinstaller.exe .\synatool.py --add-data "common/log_infra/*;common/log_infra/" --add-data "bin/*;bin" --add-data "common/*;common"

# generate executable for linux:
pyinstaller synatool.py --add-data common/log_infra/*:common/log_infra/ --add-data bin/*:bin --add-data common/*:common --onefile

# main -> creates transport and API
# API uses service
# Service is where all the business logic is implementet
# API handles and dispatches commands