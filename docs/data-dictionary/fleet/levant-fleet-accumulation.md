# Levant Fleet Accumulation

The levant fleet accumulation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant fleet accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| fleet ref | str | 12 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| created by | str | 12 |
| priority | int | 3 |
| settlement date | date | 8 |

Owner: Underwriting team.
