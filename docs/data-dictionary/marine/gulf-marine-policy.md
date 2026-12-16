# Gulf Marine Policy

The nightly batch picks up open gulf marine policy records and carries them into the bordereau extract.
The gulf marine policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| marine ref | str | 16 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| cargo class | code | 4 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| container count | int | 5 |

Owner: Claims team.
