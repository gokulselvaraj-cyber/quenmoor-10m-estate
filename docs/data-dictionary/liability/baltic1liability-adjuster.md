# Baltic1Liability Adjuster

The nightly batch picks up open baltic1liability adjuster records and carries them into the bordereau extract.
The baltic1liability adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| liability ref | str | 10 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| broker ref | str | 14 |

Owner: Reinsurance team.
