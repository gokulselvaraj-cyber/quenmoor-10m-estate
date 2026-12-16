# Iberia1Marine Route

Every change to a iberia1marine route is written to the audit table with the user id and a timestamp.
The iberia1marine route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| marine ref | str | 10 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| insured name | str | 60 |
| effective date | date | 8 |
| port of loading | str | 5 |

Owner: Operations team.
