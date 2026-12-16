# Baltic Project Certificate

The baltic project certificate is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic project certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| project ref | str | 16 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| remarks | str | 120 |

Owner: Operations team.
