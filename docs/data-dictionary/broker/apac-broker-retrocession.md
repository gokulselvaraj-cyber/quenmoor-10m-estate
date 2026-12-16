# Apac Broker Retrocession

The apac broker retrocession is created when the broker binds cover and is closed once the final settlement is posted.
The apac broker retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| broker ref | str | 10 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| line count | int | 5 |

Owner: Operations team.
