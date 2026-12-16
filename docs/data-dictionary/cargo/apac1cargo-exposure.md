# Apac1Cargo Exposure

The apac1cargo exposure is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1cargo exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| cargo ref | str | 10 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| contact email | str | 80 |
| priority | int | 3 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| broker ref | str | 14 |

Owner: Underwriting team.
