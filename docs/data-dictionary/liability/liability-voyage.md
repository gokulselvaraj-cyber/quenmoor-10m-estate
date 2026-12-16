# Liability Voyage

The liability voyage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open liability voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| liability ref | str | 10 |
| created by | str | 12 |
| container count | int | 5 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| updated ts | ts | 26 |

Owner: Operations team.
