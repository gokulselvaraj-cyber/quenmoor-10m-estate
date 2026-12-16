# Levant2Liability Recovery

The levant2liability recovery is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2liability recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| liability ref | str | 16 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| currency code | code | 3 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| contact email | str | 80 |
| insured name | str | 60 |
| container count | int | 5 |

Owner: Reinsurance team.
