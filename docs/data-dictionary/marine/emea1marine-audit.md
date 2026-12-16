# Emea1Marine Audit

Underwriting authority limits apply to the emea1marine audit; amounts above the limit go to a referral queue.
Finance reconciles the emea1marine audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| marine ref | str | 10 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| contact email | str | 80 |
| expiry date | date | 8 |
| country code | code | 2 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |

Owner: Finance team.
