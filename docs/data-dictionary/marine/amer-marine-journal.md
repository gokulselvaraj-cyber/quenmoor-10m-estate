# Amer Marine Journal

Every change to a amer marine journal is written to the audit table with the user id and a timestamp.
Finance reconciles the amer marine journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| marine ref | str | 16 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| country code | code | 2 |
| cargo class | code | 4 |
| line count | int | 5 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| currency code | code | 3 |
| quantity | int | 9 |
| updated ts | ts | 26 |

Owner: Finance team.
