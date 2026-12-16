# Storage Referral

Underwriting authority limits apply to the storage referral; amounts above the limit go to a referral queue.
Finance reconciles the storage referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| storage ref | str | 16 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| contact email | str | 80 |

Owner: Finance team.
