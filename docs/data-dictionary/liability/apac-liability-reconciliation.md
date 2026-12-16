# Apac Liability Reconciliation

Underwriting authority limits apply to the apac liability reconciliation; amounts above the limit go to a referral queue.
Finance reconciles the apac liability reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| liability ref | str | 12 |
| gross amount | dec | 15 |
| country code | code | 2 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| line count | int | 5 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |

Owner: Finance team.
