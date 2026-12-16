# Nordic Inland Recovery

Every change to a nordic inland recovery is written to the audit table with the user id and a timestamp.
Every change to a nordic inland recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| inland ref | str | 16 |
| settlement date | date | 8 |
| status code | code | 3 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| created by | str | 12 |
| rate pct | dec | 7 |

Owner: Finance team.
