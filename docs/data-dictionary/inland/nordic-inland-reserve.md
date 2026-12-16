# Nordic Inland Reserve

The nightly batch picks up open nordic inland reserve records and carries them into the bordereau extract.
The nordic inland reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| inland ref | str | 12 |
| effective date | date | 8 |
| currency code | code | 3 |
| quantity | int | 9 |
| created ts | ts | 26 |
| container count | int | 5 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| line count | int | 5 |

Owner: Claims team.
