/**
 * @file api_medianFilter.h
 * @author Swastik
 * @brief 
 * This header defines the API for a configurable median filter module
 * supporting int32_t, uint32_t, and float data types. The filter maintains
 * a sliding window of recent values and returns the median of the values
 * in the window. It is designed for use in embedded systems to reduce noise
 * in signal processing or sensor data by eliminating outliers.
 * 
 * The API provides initialization, reset, data input, median retrieval,
 * and combined input+median retrieval operations.
 * 
 * @version 0.1
 * @date 2025-05-25
 */
#ifndef API_MEDIAN_FILTER_H_
#define API_MEDIAN_FILTER_H_

#include "main.h"
//#include "r_cg_macrodriver.h"

/**
 * @brief Maximum supported window size for the median filter.
 * Must be an odd number. Valid range: 1 to 255.
 */
#define MEDIAN_FILTER_MAX_WINDOW            3U                       /*Chnaged from 5->3*/


/**
 * @brief Supported data types for median filter values.
 */
typedef enum 
{
    E_MEDIAN_FILTER_INT32 = 0,   /**< 32-bit signed integer */
    E_MEDIAN_FILTER_UINT32,     /**< 32-bit unsigned integer */
    E_MEDIAN_FILTER_FLOAT       /**< 32-bit floating-point number */
} e_medianFilterType;

/**
 * @brief Union to store a single median filter input/output value.
 */
typedef union 
{
    int32_t i32;
    uint32_t u32;
    float f32;
} u_medianValue;

/**
 * @brief Median filter state structure.
 */
typedef struct 
{
    u_medianValue buffer_ua[MEDIAN_FILTER_MAX_WINDOW]; /**< Circular buffer for input values */
    uint8_t windowSize_u8;                             /**< Active window size (must be odd and ≤ MEDIAN_FILTER_MAX_WINDOW) */
    uint8_t count_u8;                                  /**< Number of samples currently stored */
    e_medianFilterType type_e;                         /**< Data type of the input values */
} s_medianFilterHandle;

/**
 * @brief Return codes for the median filter operations.
 */
typedef enum
{
    E_MEDIAN_FILTER_OK = 0,    /**< Operation completed successfully */
    E_MEDIAN_FILTER_FAIL       /**< Operation failed due to invalid parameters or state */
} e_medianFilterReturnCode;

/**
 * @brief Initializes the median filter handle with window size and data type.
 *
 * @param afilter_sp Pointer to the median filter handle.
 * @param aWindoWSize_u8 Desired window size (must be odd and ≤ MEDIAN_FILTER_MAX_WINDOW).
 * @param aType_e Data type of the filter (INT32, UINT32, FLOAT).
 * @return E_MEDIAN_FILTER_OK on success, E_MEDIAN_FILTER_FAIL on invalid input.
 */
e_medianFilterReturnCode medianFilterInit_e(s_medianFilterHandle* afilter_sp, uint8_t aWindoWSize_u8, e_medianFilterType aType_e);

/**
 * @brief Resets the median filter's internal state.
 *
 * @param afilter_sp Pointer to the median filter handle.
 * @return E_MEDIAN_FILTER_OK on success, E_MEDIAN_FILTER_FAIL on null pointer.
 */
e_medianFilterReturnCode medianFilterReset_e(s_medianFilterHandle* afilter_sp);

/**
 * @brief Adds a new value to the median filter buffer.
 *
 * @param afilter_sp Pointer to the median filter handle.
 * @param aValue_u Value to insert into the filter.
 * @return E_MEDIAN_FILTER_OK on success, E_MEDIAN_FILTER_FAIL on null pointer.
 */
e_medianFilterReturnCode medianFilterPut_e(s_medianFilterHandle* afilter_sp, u_medianValue aValue_u);

/**
 * @brief Computes and returns the median of the current window.
 *
 * @param afilter_sp Pointer to the median filter handle.
 * @param aValue_up Pointer to store the computed median.
 * @return E_MEDIAN_FILTER_OK on success, E_MEDIAN_FILTER_FAIL on null pointer or empty buffer.
 */
e_medianFilterReturnCode medianFilterGetMedian_e(const s_medianFilterHandle* afilter_sp, u_medianValue* aValue_up);

/**
 * @brief Adds a value to the filter and retrieves the median in one step.
 *
 * @param afilter_sp Pointer to the median filter handle.
 * @param aPutValue_u Value to insert into the filter.
 * @param aGetValue_up Pointer to store the computed median.
 * @return E_MEDIAN_FILTER_OK on success, E_MEDIAN_FILTER_FAIL on null pointer or invalid state.
 */
e_medianFilterReturnCode medianFilterPutAndGetMedian_e(s_medianFilterHandle* afilter_sp, u_medianValue aPutValue_u, u_medianValue* aGetValue_up);

#endif /* API_MEDIAN_FILTER_H_ */
