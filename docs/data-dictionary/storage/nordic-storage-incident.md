# Nordic Storage Incident

Every change to a nordic storage incident is written to the audit table with the user id and a timestamp.
Every change to a nordic storage incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| storage ref | str | 16 |
| insured name | str | 60 |
| cargo class | code | 4 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| created ts | ts | 26 |

Owner: Finance team.
