# Baltic1Offshore Manifest

Finance reconciles the baltic1offshore manifest totals against the ledger at the end of each period.
The nightly batch picks up open baltic1offshore manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| offshore ref | str | 16 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| priority | int | 3 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |

Owner: Operations team.
