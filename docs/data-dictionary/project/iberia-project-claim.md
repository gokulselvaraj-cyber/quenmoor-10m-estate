# Iberia Project Claim

Every change to a iberia project claim is written to the audit table with the user id and a timestamp.
The iberia project claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| project ref | str | 12 |
| status code | code | 3 |
| container count | int | 5 |
| country code | code | 2 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |

Owner: Finance team.
