# Levant2Broker Commission

Every change to a levant2broker commission is written to the audit table with the user id and a timestamp.
Every change to a levant2broker commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| broker ref | str | 16 |
| quantity | int | 9 |
| status code | code | 3 |
| created by | str | 12 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| peril code | code | 4 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |

Owner: Finance team.
