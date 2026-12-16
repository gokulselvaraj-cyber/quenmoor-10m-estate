# Levant Broker Warranty

Underwriting authority limits apply to the levant broker warranty; amounts above the limit go to a referral queue.
Finance reconciles the levant broker warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| broker ref | str | 12 |
| container count | int | 5 |
| priority | int | 3 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| cargo class | code | 4 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
