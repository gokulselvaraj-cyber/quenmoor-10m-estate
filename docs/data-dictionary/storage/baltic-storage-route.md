# Baltic Storage Route

Every change to a baltic storage route is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic storage route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| storage ref | str | 16 |
| remarks | str | 120 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Finance team.
