# Iberia Reinsurance Route

The iberia reinsurance route is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia reinsurance route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| reinsurance ref | str | 12 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| settlement date | date | 8 |
| line count | int | 5 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| container count | int | 5 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| quantity | int | 9 |

Owner: Reinsurance team.
