# Nordic Fleet Premium

Finance reconciles the nordic fleet premium totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic fleet premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| fleet ref | str | 10 |
| created ts | ts | 26 |
| created by | str | 12 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| quantity | int | 9 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| container count | int | 5 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| priority | int | 3 |

Owner: Finance team.
