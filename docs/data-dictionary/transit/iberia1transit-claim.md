# Iberia1Transit Claim

The nightly batch picks up open iberia1transit claim records and carries them into the bordereau extract.
The iberia1transit claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| transit ref | str | 12 |
| container count | int | 5 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| priority | int | 3 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| updated ts | ts | 26 |

Owner: Operations team.
