# Iberia1Cargo Commission

Every change to a iberia1cargo commission is written to the audit table with the user id and a timestamp.
The iberia1cargo commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| cargo ref | str | 12 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| remarks | str | 120 |

Owner: Claims team.
