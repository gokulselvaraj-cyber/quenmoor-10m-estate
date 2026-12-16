# Nordic Offshore Container

The nordic offshore container is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic offshore container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| offshore ref | str | 12 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| country code | code | 2 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
