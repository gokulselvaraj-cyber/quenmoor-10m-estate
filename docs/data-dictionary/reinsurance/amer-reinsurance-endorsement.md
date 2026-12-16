# Amer Reinsurance Endorsement

The amer reinsurance endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer reinsurance endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| reinsurance ref | str | 10 |
| rate pct | dec | 7 |
| line count | int | 5 |
| container count | int | 5 |
| sum insured | dec | 15 |
| country code | code | 2 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| priority | int | 3 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| voyage ref | str | 16 |

Owner: Operations team.
