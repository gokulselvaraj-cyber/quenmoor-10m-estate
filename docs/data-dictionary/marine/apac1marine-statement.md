# Apac1Marine Statement

Finance reconciles the apac1marine statement totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1marine statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| marine ref | str | 12 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| created by | str | 12 |
| settlement date | date | 8 |
| insured name | str | 60 |

Owner: Finance team.
