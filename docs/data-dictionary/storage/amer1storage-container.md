# Amer1Storage Container

Every change to a amer1storage container is written to the audit table with the user id and a timestamp.
Every change to a amer1storage container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| storage ref | str | 16 |
| status code | code | 3 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| quantity | int | 9 |

Owner: Finance team.
