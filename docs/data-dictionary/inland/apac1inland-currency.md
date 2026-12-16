# Apac1Inland Currency

The nightly batch picks up open apac1inland currency records and carries them into the bordereau extract.
The apac1inland currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| inland ref | str | 10 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| expiry date | date | 8 |
| peril code | code | 4 |
| settlement date | date | 8 |

Owner: Claims team.
