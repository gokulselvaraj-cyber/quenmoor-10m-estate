# Iberia1Liability Exclusion

Finance reconciles the iberia1liability exclusion totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1liability exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| liability ref | str | 10 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| created by | str | 12 |
| port of loading | str | 5 |
| insured name | str | 60 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| status code | code | 3 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
