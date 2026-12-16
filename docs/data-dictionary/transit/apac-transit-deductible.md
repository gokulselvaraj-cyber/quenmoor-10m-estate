# Apac Transit Deductible

Finance reconciles the apac transit deductible totals against the ledger at the end of each period.
Every change to a apac transit deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| transit ref | str | 10 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| broker ref | str | 14 |

Owner: Finance team.
