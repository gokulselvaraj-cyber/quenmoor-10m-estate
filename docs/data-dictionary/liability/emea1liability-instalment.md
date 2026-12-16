# Emea1Liability Instalment

The nightly batch picks up open emea1liability instalment records and carries them into the bordereau extract.
The emea1liability instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| liability ref | str | 16 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| container count | int | 5 |
| created by | str | 12 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| currency code | code | 3 |

Owner: Claims team.
