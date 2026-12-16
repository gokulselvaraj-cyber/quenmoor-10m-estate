# Nordic Cargo Recovery

Underwriting authority limits apply to the nordic cargo recovery; amounts above the limit go to a referral queue.
The nordic cargo recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| cargo ref | str | 10 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| quantity | int | 9 |
| currency code | code | 3 |
| effective date | date | 8 |
| container count | int | 5 |
| created by | str | 12 |

Owner: Underwriting team.
