# Iberia1Storage Inspection

The iberia1storage inspection is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1storage inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| storage ref | str | 12 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| remarks | str | 120 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| contact email | str | 80 |
| treaty ref | str | 12 |

Owner: Operations team.
