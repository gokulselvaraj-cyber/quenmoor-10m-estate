# Nordic Offshore Cession

Every change to a nordic offshore cession is written to the audit table with the user id and a timestamp.
Every change to a nordic offshore cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| offshore ref | str | 12 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| peril code | code | 4 |

Owner: Claims team.
