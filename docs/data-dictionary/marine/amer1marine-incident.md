# Amer1Marine Incident

Every change to a amer1marine incident is written to the audit table with the user id and a timestamp.
The amer1marine incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| marine ref | str | 10 |
| created ts | ts | 26 |
| container count | int | 5 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| effective date | date | 8 |
| vessel name | str | 40 |
| currency code | code | 3 |
| status code | code | 3 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| deductible amount | dec | 15 |

Owner: Operations team.
