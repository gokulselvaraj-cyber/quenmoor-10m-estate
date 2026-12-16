# Apac Storage Port

Underwriting authority limits apply to the apac storage port; amounts above the limit go to a referral queue.
Finance reconciles the apac storage port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| storage ref | str | 10 |
| lien flag | bool | 1 |
| created by | str | 12 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| quantity | int | 9 |

Owner: Finance team.
