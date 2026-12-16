# Apac Hull Voyage

The nightly batch picks up open apac hull voyage records and carries them into the bordereau extract.
The apac hull voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| hull ref | str | 10 |
| net amount | dec | 15 |
| status code | code | 3 |
| updated ts | ts | 26 |
| line count | int | 5 |
| container count | int | 5 |
| expiry date | date | 8 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| port of loading | str | 5 |

Owner: Claims team.
