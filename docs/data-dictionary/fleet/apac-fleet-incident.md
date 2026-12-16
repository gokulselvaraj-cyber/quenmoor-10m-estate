# Apac Fleet Incident

The apac fleet incident is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac fleet incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| fleet ref | str | 16 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| status code | code | 3 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |

Owner: Claims team.
