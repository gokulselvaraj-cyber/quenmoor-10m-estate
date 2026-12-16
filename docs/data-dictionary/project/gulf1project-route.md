# Gulf1Project Route

Every change to a gulf1project route is written to the audit table with the user id and a timestamp.
Every change to a gulf1project route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| project ref | str | 10 |
| container count | int | 5 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| peril code | code | 4 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| lien flag | bool | 1 |

Owner: Finance team.
