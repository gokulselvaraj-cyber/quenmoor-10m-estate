# Apac Reinsurance Route

Underwriting authority limits apply to the apac reinsurance route; amounts above the limit go to a referral queue.
Finance reconciles the apac reinsurance route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| reinsurance ref | str | 16 |
| insured name | str | 60 |
| net amount | dec | 15 |
| peril code | code | 4 |
| priority | int | 3 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Underwriting team.
