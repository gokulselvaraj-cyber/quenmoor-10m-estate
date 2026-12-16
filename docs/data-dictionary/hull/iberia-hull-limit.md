# Iberia Hull Limit

The nightly batch picks up open iberia hull limit records and carries them into the bordereau extract.
The iberia hull limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| hull ref | str | 16 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| priority | int | 3 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| status code | code | 3 |

Owner: Operations team.
