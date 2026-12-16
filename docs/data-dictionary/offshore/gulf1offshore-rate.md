# Gulf1Offshore Rate

The gulf1offshore rate is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1offshore rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| offshore ref | str | 10 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| priority | int | 3 |
| rate pct | dec | 7 |
| vessel name | str | 40 |

Owner: Underwriting team.
