# Emea1Fleet Policy

Every change to a emea1fleet policy is written to the audit table with the user id and a timestamp.
Every change to a emea1fleet policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| fleet ref | str | 12 |
| effective date | date | 8 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| country code | code | 2 |

Owner: Finance team.
