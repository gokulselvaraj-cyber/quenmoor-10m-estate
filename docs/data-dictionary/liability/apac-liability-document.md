# Apac Liability Document

Underwriting authority limits apply to the apac liability document; amounts above the limit go to a referral queue.
Finance reconciles the apac liability document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| liability ref | str | 10 |
| lien flag | bool | 1 |
| country code | code | 2 |
| broker ref | str | 14 |
| quantity | int | 9 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| priority | int | 3 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| effective date | date | 8 |

Owner: Finance team.
