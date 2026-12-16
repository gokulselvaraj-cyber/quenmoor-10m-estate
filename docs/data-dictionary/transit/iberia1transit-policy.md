# Iberia1Transit Policy

Finance reconciles the iberia1transit policy totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1transit policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| transit ref | str | 16 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| created by | str | 12 |
| sum insured | dec | 15 |
| line count | int | 5 |
| priority | int | 3 |
| cancelled flag | bool | 1 |

Owner: Operations team.
