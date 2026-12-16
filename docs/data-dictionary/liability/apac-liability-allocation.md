# Apac Liability Allocation

Finance reconciles the apac liability allocation totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac liability allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| liability ref | str | 12 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| created ts | ts | 26 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| currency code | code | 3 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| country code | code | 2 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
