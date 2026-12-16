# Apac Liability Audit

Finance reconciles the apac liability audit totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac liability audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| liability ref | str | 10 |
| approved flag | bool | 1 |
| country code | code | 2 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| peril code | code | 4 |

Owner: Underwriting team.
