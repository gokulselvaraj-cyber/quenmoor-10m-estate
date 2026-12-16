# Iberia Cargo Condition

Every change to a iberia cargo condition is written to the audit table with the user id and a timestamp.
Every change to a iberia cargo condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| cargo ref | str | 10 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| remarks | str | 120 |
| peril code | code | 4 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
