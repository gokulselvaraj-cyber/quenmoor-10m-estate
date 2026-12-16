// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#ifndef QNM_PRICE_CAPI_H
#define QNM_PRICE_CAPI_H

#ifdef __cplusplus
extern "C" {
#endif

/* Returns 0 on success, 1 on bad arguments, 2 when no tariff row matches. */
int QnmPriceCargoQuote(const char* commodity, double insuredValue, int transitDays, double* premium);

#ifdef __cplusplus
}
#endif

#endif /* QNM_PRICE_CAPI_H */
