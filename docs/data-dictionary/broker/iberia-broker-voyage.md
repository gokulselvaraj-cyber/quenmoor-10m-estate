# Iberia Broker Voyage

Every change to a iberia broker voyage is written to the audit table with the user id and a timestamp.
The iberia broker voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| broker ref | str | 16 |
| created by | str | 12 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| contact email | str | 80 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| peril code | code | 4 |

Owner: Claims team.
