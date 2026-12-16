# Iberia1Storage Premium

Underwriting authority limits apply to the iberia1storage premium; amounts above the limit go to a referral queue.
The iberia1storage premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| storage ref | str | 16 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| priority | int | 3 |
| currency code | code | 3 |
| created by | str | 12 |
| port of loading | str | 5 |

Owner: Underwriting team.
