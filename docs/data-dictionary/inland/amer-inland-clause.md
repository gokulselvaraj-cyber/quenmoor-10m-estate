# Amer Inland Clause

Every change to a amer inland clause is written to the audit table with the user id and a timestamp.
Finance reconciles the amer inland clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| inland ref | str | 10 |
| country code | code | 2 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| port of loading | str | 5 |

Owner: Underwriting team.
