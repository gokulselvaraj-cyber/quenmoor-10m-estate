# Baltic1Cargo Retrocession

The baltic1cargo retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1cargo retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| cargo ref | str | 12 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| insured name | str | 60 |
| broker ref | str | 14 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |

Owner: Operations team.
