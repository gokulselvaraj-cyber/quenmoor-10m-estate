# Gulf1Cargo Depot

The nightly batch picks up open gulf1cargo depot records and carries them into the bordereau extract.
The gulf1cargo depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| cargo ref | str | 12 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| contact email | str | 80 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| container count | int | 5 |
| effective date | date | 8 |
| status code | code | 3 |

Owner: Claims team.
