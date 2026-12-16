# Levant2Cargo Warranty

Finance reconciles the levant2cargo warranty totals against the ledger at the end of each period.
The levant2cargo warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| cargo ref | str | 12 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| container count | int | 5 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |

Owner: Operations team.
