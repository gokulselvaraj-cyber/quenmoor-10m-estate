# Nordic Marine Settlement

The nightly batch picks up open nordic marine settlement records and carries them into the bordereau extract.
The nordic marine settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| marine ref | str | 10 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| quantity | int | 9 |

Owner: Reinsurance team.
