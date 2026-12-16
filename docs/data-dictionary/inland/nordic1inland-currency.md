# Nordic1Inland Currency

Finance reconciles the nordic1inland currency totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1inland currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| inland ref | str | 12 |
| remarks | str | 120 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Claims team.
