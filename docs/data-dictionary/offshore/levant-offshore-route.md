# Levant Offshore Route

The nightly batch picks up open levant offshore route records and carries them into the bordereau extract.
The levant offshore route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| offshore ref | str | 10 |
| voyage ref | str | 16 |
| line count | int | 5 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| insured name | str | 60 |

Owner: Finance team.
