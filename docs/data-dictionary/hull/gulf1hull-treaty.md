# Gulf1Hull Treaty

Finance reconciles the gulf1hull treaty totals against the ledger at the end of each period.
The gulf1hull treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| hull ref | str | 12 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| status code | code | 3 |
| updated ts | ts | 26 |
| priority | int | 3 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| reserve amount | dec | 15 |

Owner: Finance team.
