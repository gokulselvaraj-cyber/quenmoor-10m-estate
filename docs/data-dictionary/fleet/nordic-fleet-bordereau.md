# Nordic Fleet Bordereau

The nordic fleet bordereau is created when the broker binds cover and is closed once the final settlement is posted.
The nordic fleet bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| fleet ref | str | 10 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
