# Nordic1Marine Audit

Underwriting authority limits apply to the nordic1marine audit; amounts above the limit go to a referral queue.
Finance reconciles the nordic1marine audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| marine ref | str | 16 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| container count | int | 5 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| gross amount | dec | 15 |

Owner: Finance team.
