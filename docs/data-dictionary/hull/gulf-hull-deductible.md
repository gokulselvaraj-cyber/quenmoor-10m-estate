# Gulf Hull Deductible

The nightly batch picks up open gulf hull deductible records and carries them into the bordereau extract.
The gulf hull deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| hull ref | str | 10 |
| created by | str | 12 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| port of loading | str | 5 |
| effective date | date | 8 |
| peril code | code | 4 |
| sum insured | dec | 15 |

Owner: Operations team.
