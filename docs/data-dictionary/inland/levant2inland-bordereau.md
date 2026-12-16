# Levant2Inland Bordereau

Underwriting authority limits apply to the levant2inland bordereau; amounts above the limit go to a referral queue.
Finance reconciles the levant2inland bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| inland ref | str | 16 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| quantity | int | 9 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| container count | int | 5 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| effective date | date | 8 |
| created ts | ts | 26 |

Owner: Underwriting team.
