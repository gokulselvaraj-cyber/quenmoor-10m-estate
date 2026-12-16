# Iberia Marine Condition

Every change to a iberia marine condition is written to the audit table with the user id and a timestamp.
Every change to a iberia marine condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| marine ref | str | 10 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| priority | int | 3 |

Owner: Reinsurance team.
