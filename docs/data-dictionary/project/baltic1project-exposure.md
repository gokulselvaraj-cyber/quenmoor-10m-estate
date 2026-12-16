# Baltic1Project Exposure

The nightly batch picks up open baltic1project exposure records and carries them into the bordereau extract.
The baltic1project exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| project ref | str | 16 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| status code | code | 3 |
| currency code | code | 3 |
| created by | str | 12 |
| treaty ref | str | 12 |

Owner: Finance team.
