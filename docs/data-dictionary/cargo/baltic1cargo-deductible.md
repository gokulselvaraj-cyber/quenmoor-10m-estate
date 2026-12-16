# Baltic1Cargo Deductible

The baltic1cargo deductible is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1cargo deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| cargo ref | str | 10 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| priority | int | 3 |
| gross amount | dec | 15 |
| broker ref | str | 14 |

Owner: Underwriting team.
