# Iberia1Inland Surveyor

The nightly batch picks up open iberia1inland surveyor records and carries them into the bordereau extract.
The iberia1inland surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| inland ref | str | 10 |
| updated ts | ts | 26 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| remarks | str | 120 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| priority | int | 3 |

Owner: Reinsurance team.
