# Iberia Broker Premium

Underwriting authority limits apply to the iberia broker premium; amounts above the limit go to a referral queue.
Finance reconciles the iberia broker premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| broker ref | str | 16 |
| line count | int | 5 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |

Owner: Claims team.
