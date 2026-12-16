# Apac Fleet Clause

Underwriting authority limits apply to the apac fleet clause; amounts above the limit go to a referral queue.
Every change to a apac fleet clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| fleet ref | str | 12 |
| port of loading | str | 5 |
| line count | int | 5 |
| quantity | int | 9 |
| container count | int | 5 |
| country code | code | 2 |
| remarks | str | 120 |
| insured name | str | 60 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
