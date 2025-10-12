import os
from colorama import Fore, Style
from common.common_classes import MemBlockHeader
from common.config import SYNC_BYTES, SYNC_LEN


def initialize_file():
    if not os.path.exists('./out'):
        os.makedirs('./out')
    # Initialize files for all possible combinations of producer_id and data_format
    for producer_id in range(0, 10):
        for data_format in [1, 2]:  # Assuming channel are 1 and 2
            if os.path.isfile('./out/audio_' + str(producer_id) + '_' + str(data_format) + '.bin'):
                with open('./out/audio_' + str(producer_id) + '_' + str(data_format) + '.bin', 'wb') as f:
                    f.close()

def add_wav_header(file_name, SampleRate, BitsPerSample, NumChannels) -> None:
    '''Add a WAV header to the audio file'''
    Subchunk2Size = 0  # number of bytes
    with open(file_name[:-3] + "wav", "wb") as fOut:  # Create the file / clear previous file
        with open(file_name, 'rb') as fIn:
            byte = fIn.read(1)
            while byte:
                Subchunk2Size += 1
                byte = fIn.read(1)
        # Write Wav Header First
        ChunkID = 0x52494646
        fOut.write(ChunkID.to_bytes(4, 'big'))  # ChunkID (4 bytes)						"RIFF"

        ChunkSize = Subchunk2Size + 36
        fOut.write(ChunkSize.to_bytes(4, 'little'))  # ChunkSize (4 bytes)				36 + SubChunk2Size

        Format = 0x57415645
        fOut.write(Format.to_bytes(4, 'big'))  # Format (4 bytes)						"WAVE"

        Subchunk1ID = 0x666d7420
        fOut.write(Subchunk1ID.to_bytes(4, 'big'))  # Subchunk1ID (4 bytes)				"fmt "

        Subchunk1Size = 16
        fOut.write(Subchunk1Size.to_bytes(4, 'little'))  # Subchunk1Size (4 bytes)		16 for PCM

        AudioFormat = 1
        fOut.write(AudioFormat.to_bytes(2, 'little'))  # AudioFormat (2 bytes)			PCM = 1

        fOut.write(NumChannels.to_bytes(2, 'little'))  # NumChannels (2 bytes)

        fOut.write(SampleRate.to_bytes(4, 'little'))  # SampleRate (4 bytes)

        ByteRate = int(SampleRate * NumChannels * (BitsPerSample / 8))
        fOut.write(ByteRate.to_bytes(4, 'little'))  # ByteRate (4 bytes)					SampleRate * NumChannels * BitsPerSample/8

        BlockAlign = int(NumChannels * (BitsPerSample / 8))
        fOut.write(BlockAlign.to_bytes(2, 'little'))  # BlockAlign (2 bytes)				NumChannels * BitsPerSample/8

        fOut.write(BitsPerSample.to_bytes(2, 'little'))  # BitsPerSample (2 bytes)

        Subchunk2ID = 0x64617461
        fOut.write(Subchunk2ID.to_bytes(4, 'big'))  # Subchunk2ID (4 bytes)				"data"

        # Subchunk2Size (4 bytes)		NumSamples * NumChannels * BitsPerSample/8 (number of bytes in the data)
        fOut.write(Subchunk2Size.to_bytes(4,'little'))

        with open(file_name, 'rb') as fIn:
            byte = fIn.read(1)
            while byte:
                fOut.write(byte)
                byte = fIn.read(1)

        print("\n" + file_name[:-3] + "wav was created successfully!\n")


def parse_audio_stream(recFile):
    HEADER_SIZE = 16
    MAX_PRODUCER_ID = 10
    readSync = bytearray()
    sampleRate = bytearray(MAX_PRODUCER_ID)
    bitNum = bytearray(MAX_PRODUCER_ID)
    chNum = bytearray(MAX_PRODUCER_ID)
    firstBytesOnFile = True
    packetHeader = 0
    nonSyncByteNum = 0

    initialize_file()
    with open(recFile, 'rb') as fIn:
        readSync = fIn.read(SYNC_LEN)
        while readSync != b'':
            while readSync != SYNC_BYTES:
                if firstBytesOnFile is False:
                    hex_data = ' '.join(['{:02X}'.format(byte & 0xFF) for byte in readSync])
                    print('out of sync, read bytes:', hex_data)
                    print('packet header= ', packetHeader)
                nonSyncByteNum += 1
                readSync = fIn.read(SYNC_LEN)
            firstBytesOnFile = False
            packetHeader += 1
            readHeader = fIn.read(HEADER_SIZE)
            header = MemBlockHeader(readHeader)
            recData = fIn.read(header.num_elements * 2)
            if header.producer_id < 10:
                sampleRate[header.producer_id] = header.sampling_rate_khz
                bitNum[header.producer_id] = header.element_size
                chNum[header.producer_id] = header.data_format
            else:
                print(Fore.RED + '\nParser support up to 10 streams probably header corruption' + Style.RESET_ALL)
                print(Fore.YELLOW + 'packet number:', packetHeader)
                print(Fore.YELLOW + 'Address=', hex((packetHeader-1)*(480*2+HEADER_SIZE+SYNC_LEN)+nonSyncByteNum*2))
                print(Fore.YELLOW + ''.join('{:02x} '.format(x) for x in readHeader))
            try:
                with open('./out/audio_' + str(header.producer_id) + '_' + str(header.data_format) + '.bin', 'ab') as f:
                    f.write(recData)
            except Exception as e:
                print(f"Error: {e}")
            readSync = fIn.read(SYNC_LEN)

    print('Writing parsed data to files ./out/*.bin; *.wav :')
    for producer_id in range(0, MAX_PRODUCER_ID):
        for data_format in [1, 2]:  # Assuming channel are 1 and 2
            if os.path.isfile('./out/audio_' + str(producer_id) + '_' + str(data_format) + '.bin'):
                if os.path.getsize('./out/audio_' + str(producer_id) + '_' + str(data_format) + '.bin') != 0:
                    add_wav_header('./out/audio_' + str(producer_id) + '_' + str(data_format) + '.bin',
                                    sampleRate[header.producer_id]*1000,
                                    bitNum[header.producer_id]*8, 1)