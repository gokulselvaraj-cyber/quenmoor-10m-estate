# Nordic1Cargo Cession

The nordic1cargo cession is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1cargo cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| cargo ref | str | 10 |
| quantity | int | 9 |
| created ts | ts | 26 |
| line count | int | 5 |
| contact email | str | 80 |
| vessel name | str | 40 |
| currency code | code | 3 |
| status code | code | 3 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
