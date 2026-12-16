# Iberia Storage Ledger

Underwriting authority limits apply to the iberia storage ledger; amounts above the limit go to a referral queue.
Finance reconciles the iberia storage ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| storage ref | str | 10 |
| effective date | date | 8 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |

Owner: Claims team.
