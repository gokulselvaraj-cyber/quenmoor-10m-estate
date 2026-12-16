# Apac1Transit Surveyor

The nightly batch picks up open apac1transit surveyor records and carries them into the bordereau extract.
The apac1transit surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| transit ref | str | 12 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| country code | code | 2 |
| net amount | dec | 15 |
| created ts | ts | 26 |

Owner: Underwriting team.
