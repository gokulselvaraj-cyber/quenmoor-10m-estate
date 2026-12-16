# Gulf1Transit Statement

The gulf1transit statement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1transit statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| transit ref | str | 10 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| priority | int | 3 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| peril code | code | 4 |
| updated ts | ts | 26 |

Owner: Underwriting team.
