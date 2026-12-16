# Reinsurance Referral

Every change to a reinsurance referral is written to the audit table with the user id and a timestamp.
The reinsurance referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| reinsurance ref | str | 16 |
| gross amount | dec | 15 |
| status code | code | 3 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| expiry date | date | 8 |

Owner: Finance team.
