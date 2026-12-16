# Nordic Fleet Coverage

The nordic fleet coverage is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic fleet coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| fleet ref | str | 10 |
| vessel name | str | 40 |
| effective date | date | 8 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Operations team.
