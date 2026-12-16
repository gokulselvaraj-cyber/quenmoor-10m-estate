# Emea Offshore Payment

The emea offshore payment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea offshore payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| offshore ref | str | 16 |
| line count | int | 5 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| priority | int | 3 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |

Owner: Operations team.
