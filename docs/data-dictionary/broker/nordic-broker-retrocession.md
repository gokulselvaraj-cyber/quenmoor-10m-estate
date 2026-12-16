# Nordic Broker Retrocession

Finance reconciles the nordic broker retrocession totals against the ledger at the end of each period.
The nordic broker retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| broker ref | str | 10 |
| created by | str | 12 |
| remarks | str | 120 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| container count | int | 5 |
| created ts | ts | 26 |

Owner: Operations team.
