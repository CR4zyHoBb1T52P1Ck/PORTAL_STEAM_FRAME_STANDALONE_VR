#pragma once
#include <cmath>
// Only the bilinear reference at exact native dimensions is an identity.
// SGSR still performs its edge/sharpen filter at 1:1 and must never bypass.
namespace SpatialReference11 {
inline bool Dimension(double value) {
    return std::isfinite(value)&&value>=1&&value<=16384&&value==std::floor(value);
}
inline bool Bypass(int mode,double inputWidth,double inputHeight,
                   double outputWidth,double outputHeight,bool byteRgba) {
    return mode==3&&byteRgba&&Dimension(inputWidth)&&Dimension(inputHeight)
        &&Dimension(outputWidth)&&Dimension(outputHeight)
        &&inputWidth==outputWidth&&inputHeight==outputHeight;
}
inline bool StereoBypass(int mode,double leftWidth,double leftHeight,
                         double rightWidth,double rightHeight,
                         double outputWidth,double outputHeight,
                         bool leftByteRgba,bool rightByteRgba) {
    return Bypass(mode,leftWidth,leftHeight,outputWidth,outputHeight,leftByteRgba)
        &&Bypass(mode,rightWidth,rightHeight,outputWidth,outputHeight,rightByteRgba);
}

}
