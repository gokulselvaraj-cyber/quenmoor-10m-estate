# Levant2Marine Allocation

The levant2marine allocation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2marine allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| marine ref | str | 16 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| created ts | ts | 26 |

Owner: Underwriting team.
