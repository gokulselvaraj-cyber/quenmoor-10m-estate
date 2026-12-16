# Gulf Hull Carrier

The nightly batch picks up open gulf hull carrier records and carries them into the bordereau extract.
The gulf hull carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| hull ref | str | 16 |
| settlement date | date | 8 |
| peril code | code | 4 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| priority | int | 3 |

Owner: Claims team.
