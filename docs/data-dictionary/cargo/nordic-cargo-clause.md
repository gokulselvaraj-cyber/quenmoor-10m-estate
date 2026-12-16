# Nordic Cargo Clause

Every change to a nordic cargo clause is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic cargo clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| cargo ref | str | 10 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| effective date | date | 8 |
| quantity | int | 9 |
| priority | int | 3 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| insured name | str | 60 |

Owner: Finance team.
