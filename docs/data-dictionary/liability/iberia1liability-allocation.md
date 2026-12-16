# Iberia1Liability Allocation

Underwriting authority limits apply to the iberia1liability allocation; amounts above the limit go to a referral queue.
Finance reconciles the iberia1liability allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| liability ref | str | 12 |
| port of loading | str | 5 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| country code | code | 2 |
| updated ts | ts | 26 |
| priority | int | 3 |
| treaty ref | str | 12 |

Owner: Operations team.
