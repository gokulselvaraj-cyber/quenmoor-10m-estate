# Nordic1Liability Clause

Every change to a nordic1liability clause is written to the audit table with the user id and a timestamp.
Every change to a nordic1liability clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| liability ref | str | 16 |
| currency code | code | 3 |
| cargo class | code | 4 |
| effective date | date | 8 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| container count | int | 5 |
| line count | int | 5 |
| broker ref | str | 14 |

Owner: Reinsurance team.
