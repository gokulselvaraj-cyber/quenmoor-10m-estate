# Baltic1Broker Treaty

Finance reconciles the baltic1broker treaty totals against the ledger at the end of each period.
The baltic1broker treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| broker ref | str | 12 |
| currency code | code | 3 |
| created by | str | 12 |
| sum insured | dec | 15 |
| priority | int | 3 |
| quantity | int | 9 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| contact email | str | 80 |

Owner: Finance team.
