# Amer Storage Slip

The amer storage slip is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer storage slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| storage ref | str | 16 |
| settlement date | date | 8 |
| priority | int | 3 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |

Owner: Operations team.
