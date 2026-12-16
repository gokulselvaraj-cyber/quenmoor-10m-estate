# Baltic Cargo Carrier

Finance reconciles the baltic cargo carrier totals against the ledger at the end of each period.
The baltic cargo carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| cargo ref | str | 10 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| container count | int | 5 |
| port of loading | str | 5 |
| quantity | int | 9 |

Owner: Operations team.
