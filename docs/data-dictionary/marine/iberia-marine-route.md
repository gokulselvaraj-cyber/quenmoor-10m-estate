# Iberia Marine Route

Underwriting authority limits apply to the iberia marine route; amounts above the limit go to a referral queue.
The iberia marine route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| marine ref | str | 10 |
| effective date | date | 8 |
| remarks | str | 120 |
| country code | code | 2 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| container count | int | 5 |
| line count | int | 5 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| peril code | code | 4 |

Owner: Operations team.
