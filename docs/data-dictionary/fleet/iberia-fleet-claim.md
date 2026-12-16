# Iberia Fleet Claim

Finance reconciles the iberia fleet claim totals against the ledger at the end of each period.
The iberia fleet claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| fleet ref | str | 10 |
| status code | code | 3 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| container count | int | 5 |
| quantity | int | 9 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Operations team.
