# Storage Surveyor

The nightly batch picks up open storage surveyor records and carries them into the bordereau extract.
The storage surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| storage ref | str | 10 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| country code | code | 2 |

Owner: Underwriting team.
