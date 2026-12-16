# Amer1Liability Route

The amer1liability route is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1liability route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| liability ref | str | 12 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| status code | code | 3 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| line count | int | 5 |
| container count | int | 5 |
| remarks | str | 120 |

Owner: Operations team.
