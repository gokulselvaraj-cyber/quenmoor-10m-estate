# Nordic Storage Recovery

The nordic storage recovery is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic storage recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| storage ref | str | 16 |
| country code | code | 2 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| status code | code | 3 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Operations team.
