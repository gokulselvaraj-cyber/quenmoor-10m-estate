# Levant Reinsurance Clause

Every change to a levant reinsurance clause is written to the audit table with the user id and a timestamp.
Every change to a levant reinsurance clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| reinsurance ref | str | 16 |
| effective date | date | 8 |
| line count | int | 5 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| status code | code | 3 |
| container count | int | 5 |
| remarks | str | 120 |
| port of loading | str | 5 |
| quantity | int | 9 |

Owner: Claims team.
