/**
 * @file medianFilter.c
 * @author Swastik
 * @brief Implementation of a type-generic median filter for embedded systems.
 *        This file provides the internal logic for inserting new values, maintaining a sliding window,
 *        and calculating the median for int32_t, uint32_t, and float data types.
 *        Useful for reducing noise in sensor signals and other time-series data streams.
 * 
 * @version 0.1
 * @date 2025-05-25
 */
#include "medianFilter.h"
#include "api_medianFilter.h"


e_medianFilterReturnCode medianFilterInit_e(s_medianFilterHandle* afilter_sp, uint8_t aWindoWSize_u8, e_medianFilterType aType_e)
{
    uint8_t lIterator_u8;
    e_medianFilterReturnCode  lReturnCode_e= E_MEDIAN_FILTER_OK;

    if ((afilter_sp == NULL) || (aWindoWSize_u8 == 0U) || (aWindoWSize_u8 > MEDIAN_FILTER_MAX_WINDOW) || ((aWindoWSize_u8 % 2U) == 0U))
    {
        lReturnCode_e= E_MEDIAN_FILTER_FAIL;
    }
    else
    {

        afilter_sp->windowSize_u8 = aWindoWSize_u8;
        afilter_sp->count_u8 = 0U;
        afilter_sp->type_e = aType_e;

        for (lIterator_u8 = 0U; lIterator_u8 < MEDIAN_FILTER_MAX_WINDOW; lIterator_u8++)
        {
            afilter_sp->buffer_ua[lIterator_u8].i32 = 0U;
        }
    }

    return lReturnCode_e;
   
}

e_medianFilterReturnCode medianFilterReset_e(s_medianFilterHandle* afilter_sp)
{
    uint8_t lIterator_u8;
    e_medianFilterReturnCode  lReturnCode_e= E_MEDIAN_FILTER_OK;
    if (afilter_sp == NULL)
    {
        lReturnCode_e= E_MEDIAN_FILTER_FAIL;
    }
    else
    {
        afilter_sp->count_u8 = 0U;

        for (lIterator_u8= 0U; lIterator_u8 < MEDIAN_FILTER_MAX_WINDOW; lIterator_u8++)
        {
            afilter_sp->buffer_ua[lIterator_u8].i32 = 0U;
        }
    }

    return lReturnCode_e;
}

e_medianFilterReturnCode medianFilterPut_e(s_medianFilterHandle* afilter_sp, u_medianValue aValue_u)
{
    uint8_t lIterator_u8;
    e_medianFilterReturnCode  lReturnCode_e= E_MEDIAN_FILTER_OK;
    if (afilter_sp == NULL)
    {
        lReturnCode_e= E_MEDIAN_FILTER_FAIL;
    }
    else
    {
        if (afilter_sp->count_u8 < afilter_sp->windowSize_u8)
        {
            afilter_sp->buffer_ua[afilter_sp->count_u8] = aValue_u;
            afilter_sp->count_u8++;
        }
        else
        {
            for (lIterator_u8 = 1U; lIterator_u8 < afilter_sp->windowSize_u8; lIterator_u8++)
            {
                afilter_sp->buffer_ua[lIterator_u8 - 1U] = afilter_sp->buffer_ua[lIterator_u8];
            }
            afilter_sp->buffer_ua[afilter_sp->windowSize_u8 - 1U] = aValue_u;
        }

    }

    return lReturnCode_e;
}

e_medianFilterReturnCode medianFilterGetMedian_e(const s_medianFilterHandle* afilter_sp, u_medianValue* aValue_up)
{
    u_medianValue lSorted_ua[MEDIAN_FILTER_MAX_WINDOW];
    u_medianValue lKey_u;
    uint8_t lIteratorI_u8;
    uint8_t lIteratorJ_u8;
    e_medianFilterReturnCode lReturnCode_e = E_MEDIAN_FILTER_OK;

    if ((afilter_sp == NULL) || (aValue_up == NULL) || (afilter_sp->count_u8 == 0U))
    {
        lReturnCode_e = E_MEDIAN_FILTER_FAIL;
    }
    else
    {
        for (lIteratorI_u8 = 0U; lIteratorI_u8 < afilter_sp->count_u8; lIteratorI_u8++)
        {
            lSorted_ua[lIteratorI_u8] = afilter_sp->buffer_ua[lIteratorI_u8];
        }

        for (lIteratorI_u8 = 1U; lIteratorI_u8 < afilter_sp->count_u8; lIteratorI_u8++)
        {
            lKey_u = lSorted_ua[lIteratorI_u8];
            lIteratorJ_u8 = lIteratorI_u8;

            while ((lIteratorJ_u8 > 0U) && (
                ((afilter_sp->type_e == E_MEDIAN_FILTER_INT32)  && (lSorted_ua[lIteratorJ_u8 - 1U].i32 > lKey_u.i32)) ||
                ((afilter_sp->type_e == E_MEDIAN_FILTER_UINT32) && (lSorted_ua[lIteratorJ_u8 - 1U].u32 > lKey_u.u32)) ||
                ((afilter_sp->type_e == E_MEDIAN_FILTER_FLOAT)  && (lSorted_ua[lIteratorJ_u8 - 1U].f32 > lKey_u.f32))
            ))
            {
                lSorted_ua[lIteratorJ_u8] = lSorted_ua[lIteratorJ_u8 - 1U];
                lIteratorJ_u8--;
            }
            lSorted_ua[lIteratorJ_u8] = lKey_u;
        }

        *aValue_up = lSorted_ua[afilter_sp->count_u8 / 2U];
    }

    return lReturnCode_e;
}

e_medianFilterReturnCode medianFilterPutAndGetMedian_e(s_medianFilterHandle* afilter_sp, u_medianValue aPutValue_u, u_medianValue* aGetValue_up)
{
    e_medianFilterReturnCode lReturnCode_e = E_MEDIAN_FILTER_OK;

    if ((afilter_sp == NULL) || (aGetValue_up == NULL))
    {
        lReturnCode_e = E_MEDIAN_FILTER_FAIL;
    }
    else
    {
        (void)medianFilterPut_e(afilter_sp, aPutValue_u);
        lReturnCode_e = medianFilterGetMedian_e(afilter_sp, aGetValue_up);
    }

    return lReturnCode_e;
}