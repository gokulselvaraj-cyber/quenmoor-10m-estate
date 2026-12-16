# Iberia Liability Voyage

The iberia liability voyage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia liability voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| liability ref | str | 16 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| remarks | str | 120 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |

Owner: Operations team.
