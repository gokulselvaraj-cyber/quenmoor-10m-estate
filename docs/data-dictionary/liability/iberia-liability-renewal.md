# Iberia Liability Renewal

The nightly batch picks up open iberia liability renewal records and carries them into the bordereau extract.
The iberia liability renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| liability ref | str | 12 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| created by | str | 12 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| vessel name | str | 40 |
| settlement date | date | 8 |

Owner: Operations team.
