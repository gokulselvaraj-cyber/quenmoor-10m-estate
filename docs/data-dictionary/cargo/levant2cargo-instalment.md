# Levant2Cargo Instalment

Every change to a levant2cargo instalment is written to the audit table with the user id and a timestamp.
The levant2cargo instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| cargo ref | str | 10 |
| peril code | code | 4 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| line count | int | 5 |

Owner: Finance team.
