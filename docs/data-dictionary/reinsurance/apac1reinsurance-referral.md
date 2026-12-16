# Apac1Reinsurance Referral

The apac1reinsurance referral is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1reinsurance referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| reinsurance ref | str | 10 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| status code | code | 3 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Finance team.
