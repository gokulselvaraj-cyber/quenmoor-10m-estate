# Emea Broker Surveyor

The nightly batch picks up open emea broker surveyor records and carries them into the bordereau extract.
The emea broker surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| broker ref | str | 16 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| status code | code | 3 |
| created by | str | 12 |
| country code | code | 2 |
| settlement date | date | 8 |

Owner: Underwriting team.
