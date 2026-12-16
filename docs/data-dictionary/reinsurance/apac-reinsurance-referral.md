# Apac Reinsurance Referral

The apac reinsurance referral is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac reinsurance referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| reinsurance ref | str | 16 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| country code | code | 2 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| peril code | code | 4 |
| currency code | code | 3 |
| quantity | int | 9 |
| contact email | str | 80 |

Owner: Operations team.
