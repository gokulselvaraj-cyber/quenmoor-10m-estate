# Gulf1Liability Rate

Finance reconciles the gulf1liability rate totals against the ledger at the end of each period.
The gulf1liability rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| liability ref | str | 10 |
| quantity | int | 9 |
| contact email | str | 80 |
| created by | str | 12 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| insured name | str | 60 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Finance team.
