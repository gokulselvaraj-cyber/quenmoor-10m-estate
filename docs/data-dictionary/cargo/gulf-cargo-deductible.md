# Gulf Cargo Deductible

The gulf cargo deductible is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf cargo deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| cargo ref | str | 12 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| currency code | code | 3 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| port of loading | str | 5 |

Owner: Operations team.
