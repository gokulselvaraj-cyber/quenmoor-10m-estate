# Amer1Liability Audit

Finance reconciles the amer1liability audit totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1liability audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| liability ref | str | 16 |
| currency code | code | 3 |
| status code | code | 3 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| contact email | str | 80 |
| priority | int | 3 |
| vessel name | str | 40 |
| gross amount | dec | 15 |

Owner: Finance team.
