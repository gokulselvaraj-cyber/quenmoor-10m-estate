# Gulf Offshore Manifest

The gulf offshore manifest is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf offshore manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| offshore ref | str | 10 |
| treaty ref | str | 12 |
| line count | int | 5 |
| peril code | code | 4 |
| priority | int | 3 |
| created ts | ts | 26 |
| container count | int | 5 |
| created by | str | 12 |
| currency code | code | 3 |

Owner: Operations team.
