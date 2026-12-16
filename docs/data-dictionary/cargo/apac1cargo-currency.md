# Apac1Cargo Currency

The apac1cargo currency is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1cargo currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| cargo ref | str | 16 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| container count | int | 5 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
