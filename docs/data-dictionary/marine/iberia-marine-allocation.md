# Iberia Marine Allocation

Underwriting authority limits apply to the iberia marine allocation; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia marine allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| marine ref | str | 12 |
| container count | int | 5 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| country code | code | 2 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| treaty ref | str | 12 |

Owner: Underwriting team.
