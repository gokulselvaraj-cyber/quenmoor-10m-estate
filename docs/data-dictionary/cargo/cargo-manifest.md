# Cargo Manifest

Finance reconciles the cargo manifest totals against the ledger at the end of each period.
Underwriting authority limits apply to the cargo manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| cargo ref | str | 12 |
| container count | int | 5 |
| country code | code | 2 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| created by | str | 12 |
| effective date | date | 8 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| line count | int | 5 |

Owner: Claims team.
