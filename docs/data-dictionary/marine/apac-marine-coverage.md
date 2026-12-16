# Apac Marine Coverage

The nightly batch picks up open apac marine coverage records and carries them into the bordereau extract.
The apac marine coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| marine ref | str | 12 |
| settlement date | date | 8 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| vessel name | str | 40 |

Owner: Claims team.
