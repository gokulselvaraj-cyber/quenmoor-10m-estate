# Gulf1Cargo Route

The nightly batch picks up open gulf1cargo route records and carries them into the bordereau extract.
The gulf1cargo route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| cargo ref | str | 12 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Claims team.
