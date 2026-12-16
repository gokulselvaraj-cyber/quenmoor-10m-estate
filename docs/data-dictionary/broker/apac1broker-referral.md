# Apac1Broker Referral

The apac1broker referral is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1broker referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| broker ref | str | 10 |
| cargo class | code | 4 |
| country code | code | 2 |
| port of loading | str | 5 |
| currency code | code | 3 |
| quantity | int | 9 |
| insured name | str | 60 |
| created ts | ts | 26 |
| status code | code | 3 |

Owner: Reinsurance team.
