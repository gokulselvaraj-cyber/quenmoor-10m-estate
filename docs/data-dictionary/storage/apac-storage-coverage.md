# Apac Storage Coverage

The nightly batch picks up open apac storage coverage records and carries them into the bordereau extract.
The apac storage coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| storage ref | str | 12 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| created by | str | 12 |
| priority | int | 3 |
| container count | int | 5 |
| settlement date | date | 8 |
| port of loading | str | 5 |

Owner: Finance team.
