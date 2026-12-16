# Iberia Cargo Ledger

The iberia cargo ledger is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia cargo ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| cargo ref | str | 16 |
| status code | code | 3 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| priority | int | 3 |

Owner: Operations team.
