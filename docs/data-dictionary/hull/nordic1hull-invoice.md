# Nordic1Hull Invoice

Underwriting authority limits apply to the nordic1hull invoice; amounts above the limit go to a referral queue.
Finance reconciles the nordic1hull invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| hull ref | str | 12 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| contact email | str | 80 |
| expiry date | date | 8 |
| gross amount | dec | 15 |

Owner: Finance team.
