# Iberia1Liability Condition

Every change to a iberia1liability condition is written to the audit table with the user id and a timestamp.
Every change to a iberia1liability condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| liability ref | str | 12 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| currency code | code | 3 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
