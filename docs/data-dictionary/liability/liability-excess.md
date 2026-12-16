# Liability Excess

The liability excess is created when the broker binds cover and is closed once the final settlement is posted.
The liability excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| liability ref | str | 10 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| quantity | int | 9 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| insured name | str | 60 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
