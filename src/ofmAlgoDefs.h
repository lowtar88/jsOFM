#ifndef _OFMALGODEFS_H_
#define _OFMALGODEFS_H_

/// @file ofmAlgoDefs.h
/// @brief list of algorithms for out-of-focus measurement.

/// enumeration of available OFM algorithms
enum class OFMAlgoMethod {
    /// default value
    None = -1,
    /// Algorithm based on image Variance of Laplacian
    VarianceOfLaplacian,
    /// Algorithm based on Tenengrad method
    Tenengrad,
    /// Algorithm based on Brenner's focus measure
    Brenner,
    /// Algorithm based on SML (Sum Modified Laplacian)
    SML,
    /// Algorithm based on Wavelet Transform
    WaveletTransform,
    /// Algorithm based on Entropy-based focus measure
    EntropyBased,
};


#endif // _OFMALGODEFS_H_