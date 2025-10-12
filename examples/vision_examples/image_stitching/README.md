# Image stiching

## Description

This process involves capturing Full HD (1920x1080) frames, which are then segmented into four quadrants due to hardware JPEG encoder constraints. Each quadrant undergoes independent encoding before being transmitted to Synatool, where they are meticulously stitched to reconstruct the complete high-resolution image.

> Note: Image Stitching is not a standalone application in the SRSDK. It is supported only as part of the DOORBELL use case and cannot be built separately. As a result, there are no individual build steps available for Image Stitching.
