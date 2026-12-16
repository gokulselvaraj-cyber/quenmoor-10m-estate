# Emea Fleet Lineslip

Every change to a emea fleet lineslip is written to the audit table with the user id and a timestamp.
The emea fleet lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| fleet ref | str | 16 |
| settlement date | date | 8 |
| quantity | int | 9 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| created by | str | 12 |
| voyage ref | str | 16 |

Owner: Finance team.
