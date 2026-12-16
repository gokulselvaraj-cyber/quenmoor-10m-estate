# Apac1Inland Accumulation

Underwriting authority limits apply to the apac1inland accumulation; amounts above the limit go to a referral queue.
Finance reconciles the apac1inland accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| inland ref | str | 16 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| contact email | str | 80 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| priority | int | 3 |

Owner: Finance team.
