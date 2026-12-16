# Iberia Cargo Reserve

The iberia cargo reserve is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia cargo reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| cargo ref | str | 10 |
| effective date | date | 8 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| remarks | str | 120 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| priority | int | 3 |
| rate pct | dec | 7 |

Owner: Claims team.
