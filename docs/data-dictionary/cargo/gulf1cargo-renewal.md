# Gulf1Cargo Renewal

The nightly batch picks up open gulf1cargo renewal records and carries them into the bordereau extract.
The gulf1cargo renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| cargo ref | str | 12 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| created by | str | 12 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| rate pct | dec | 7 |

Owner: Finance team.
