# Iberia Project Clause

Every change to a iberia project clause is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia project clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| project ref | str | 16 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| peril code | code | 4 |
| status code | code | 3 |
| container count | int | 5 |

Owner: Finance team.
