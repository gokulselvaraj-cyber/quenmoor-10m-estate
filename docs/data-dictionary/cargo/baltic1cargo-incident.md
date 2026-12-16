# Baltic1Cargo Incident

The baltic1cargo incident is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1cargo incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| cargo ref | str | 12 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| created by | str | 12 |
| port of loading | str | 5 |

Owner: Finance team.
