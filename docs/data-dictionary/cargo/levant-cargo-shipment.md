# Levant Cargo Shipment

Underwriting authority limits apply to the levant cargo shipment; amounts above the limit go to a referral queue.
Finance reconciles the levant cargo shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| cargo ref | str | 10 |
| effective date | date | 8 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Claims team.
