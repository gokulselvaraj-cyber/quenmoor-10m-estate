# Apac Project Cession

The nightly batch picks up open apac project cession records and carries them into the bordereau extract.
The apac project cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| project ref | str | 12 |
| quantity | int | 9 |
| peril code | code | 4 |
| currency code | code | 3 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| remarks | str | 120 |
| status code | code | 3 |

Owner: Claims team.
