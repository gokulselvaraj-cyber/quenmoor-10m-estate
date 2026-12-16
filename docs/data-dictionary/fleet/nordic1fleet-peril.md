# Nordic1Fleet Peril

Finance reconciles the nordic1fleet peril totals against the ledger at the end of each period.
The nordic1fleet peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| fleet ref | str | 10 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| line count | int | 5 |
| effective date | date | 8 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| quantity | int | 9 |

Owner: Operations team.
