# Nordic Broker Referral

The nordic broker referral is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic broker referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| broker ref | str | 10 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| quantity | int | 9 |
| status code | code | 3 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| approved flag | bool | 1 |

Owner: Underwriting team.
