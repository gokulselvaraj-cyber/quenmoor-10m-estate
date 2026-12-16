# Iberia1Liability Route

The nightly batch picks up open iberia1liability route records and carries them into the bordereau extract.
The iberia1liability route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| liability ref | str | 10 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| port of loading | str | 5 |

Owner: Operations team.
