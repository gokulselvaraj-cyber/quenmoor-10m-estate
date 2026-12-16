# Amer Offshore Coverage

The nightly batch picks up open amer offshore coverage records and carries them into the bordereau extract.
The amer offshore coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| offshore ref | str | 12 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| peril code | code | 4 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| tax amount | dec | 13 |

Owner: Finance team.
