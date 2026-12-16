# Iberia1Reinsurance Peril

The iberia1reinsurance peril is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1reinsurance peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| reinsurance ref | str | 16 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| contact email | str | 80 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |

Owner: Claims team.
