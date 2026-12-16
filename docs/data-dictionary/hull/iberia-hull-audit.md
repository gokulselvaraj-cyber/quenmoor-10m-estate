# Iberia Hull Audit

The iberia hull audit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia hull audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| hull ref | str | 12 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| container count | int | 5 |

Owner: Finance team.
