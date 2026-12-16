# Gulf1Fleet Exposure

Finance reconciles the gulf1fleet exposure totals against the ledger at the end of each period.
The nightly batch picks up open gulf1fleet exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| fleet ref | str | 12 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |

Owner: Finance team.
