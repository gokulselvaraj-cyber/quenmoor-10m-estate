# Nordic Reinsurance Insured

Every change to a nordic reinsurance insured is written to the audit table with the user id and a timestamp.
The nordic reinsurance insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| reinsurance ref | str | 10 |
| status code | code | 3 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| container count | int | 5 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| country code | code | 2 |

Owner: Operations team.
