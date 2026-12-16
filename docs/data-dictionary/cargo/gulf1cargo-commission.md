# Gulf1Cargo Commission

The gulf1cargo commission is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1cargo commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| cargo ref | str | 12 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| status code | code | 3 |
| container count | int | 5 |
| treaty ref | str | 12 |
| created by | str | 12 |
| deductible amount | dec | 15 |

Owner: Finance team.
