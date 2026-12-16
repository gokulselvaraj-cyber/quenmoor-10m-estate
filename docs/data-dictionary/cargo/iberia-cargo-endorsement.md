# Iberia Cargo Endorsement

The iberia cargo endorsement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia cargo endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| cargo ref | str | 16 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| priority | int | 3 |
| remarks | str | 120 |
| gross amount | dec | 15 |

Owner: Operations team.
