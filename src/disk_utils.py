import os
import tarfile
import zstandard as zstd

def compress_folder(folder_path, output_path, level=10):
    tar_path = f"{output_path}.tar"
    zst_path = f"{output_path}.tar.zst"

    with tarfile.open(tar_path, "w:tar") as tf:

        def safe_filter(tarinfo):
            try:
                fullpath = os.path.join(folder_path, tarinfo.name)
                os.listdir(fullpath) if os.path.isdir(fullpath) else None
            except PermissionError:
                return None
            return tarinfo

        tf.add(folder_path, arcname=".", filter=safe_filter)

    compressor = zstd.ZstdCompressor(level)
    with open(tar_path, "rb") as f_in, open(zst_path, "wb") as f_out:
        compressor.copy_stream(f_in, f_out)

    if os.path.exists(tar_path):
        os.remove(tar_path)