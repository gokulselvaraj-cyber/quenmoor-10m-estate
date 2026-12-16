# Apac1Liability Deductible

Underwriting authority limits apply to the apac1liability deductible; amounts above the limit go to a referral queue.
Finance reconciles the apac1liability deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| liability ref | str | 16 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| status code | code | 3 |
| expiry date | date | 8 |

Owner: Reinsurance team.
