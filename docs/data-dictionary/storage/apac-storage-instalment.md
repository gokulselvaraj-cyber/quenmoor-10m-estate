# Apac Storage Instalment

Underwriting authority limits apply to the apac storage instalment; amounts above the limit go to a referral queue.
Finance reconciles the apac storage instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| storage ref | str | 10 |
| expiry date | date | 8 |
| currency code | code | 3 |
| net amount | dec | 15 |
| insured name | str | 60 |
| container count | int | 5 |
| treaty ref | str | 12 |
| status code | code | 3 |
| settlement date | date | 8 |

Owner: Reinsurance team.
