# Nordic Reinsurance Deductible

The nordic reinsurance deductible is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic reinsurance deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| reinsurance ref | str | 16 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| status code | code | 3 |
| expiry date | date | 8 |
| line count | int | 5 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |

Owner: Operations team.
