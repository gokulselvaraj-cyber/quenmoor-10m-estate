# Levant Hull Reserve

The levant hull reserve is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant hull reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| hull ref | str | 12 |
| insured name | str | 60 |
| created ts | ts | 26 |
| quantity | int | 9 |
| priority | int | 3 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Finance team.
