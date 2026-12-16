# Nordic1Inland Deductible

The nightly batch picks up open nordic1inland deductible records and carries them into the bordereau extract.
The nordic1inland deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| inland ref | str | 16 |
| line count | int | 5 |
| currency code | code | 3 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| quantity | int | 9 |

Owner: Claims team.
