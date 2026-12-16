# Iberia Inland Audit

Underwriting authority limits apply to the iberia inland audit; amounts above the limit go to a referral queue.
Finance reconciles the iberia inland audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| inland ref | str | 12 |
| currency code | code | 3 |
| contact email | str | 80 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |

Owner: Finance team.
