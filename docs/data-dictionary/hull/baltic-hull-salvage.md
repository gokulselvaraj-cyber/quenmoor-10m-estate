# Baltic Hull Salvage

The baltic hull salvage is created when the broker binds cover and is closed once the final settlement is posted.
The baltic hull salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| hull ref | str | 12 |
| status code | code | 3 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
