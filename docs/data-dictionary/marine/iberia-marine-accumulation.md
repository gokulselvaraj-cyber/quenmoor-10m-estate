# Iberia Marine Accumulation

Underwriting authority limits apply to the iberia marine accumulation; amounts above the limit go to a referral queue.
Finance reconciles the iberia marine accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| marine ref | str | 16 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| container count | int | 5 |
| insured name | str | 60 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| expiry date | date | 8 |

Owner: Finance team.
