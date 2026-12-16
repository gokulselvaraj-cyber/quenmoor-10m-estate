# Amer Inland Policy

Finance reconciles the amer inland policy totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer inland policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| inland ref | str | 10 |
| created by | str | 12 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| line count | int | 5 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Finance team.
