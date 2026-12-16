# Gulf Project Adjuster

The gulf project adjuster is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf project adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| project ref | str | 12 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| container count | int | 5 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Finance team.
