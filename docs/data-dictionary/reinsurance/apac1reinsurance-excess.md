# Apac1Reinsurance Excess

Every change to a apac1reinsurance excess is written to the audit table with the user id and a timestamp.
The apac1reinsurance excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| reinsurance ref | str | 10 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| gross amount | dec | 15 |
| line count | int | 5 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| expiry date | date | 8 |

Owner: Operations team.
