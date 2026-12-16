# Apac Offshore Instalment

The apac offshore instalment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac offshore instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| offshore ref | str | 10 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
