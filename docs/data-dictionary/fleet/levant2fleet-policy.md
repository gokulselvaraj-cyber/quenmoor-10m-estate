# Levant2Fleet Policy

Underwriting authority limits apply to the levant2fleet policy; amounts above the limit go to a referral queue.
Finance reconciles the levant2fleet policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| fleet ref | str | 16 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| created by | str | 12 |

Owner: Underwriting team.
