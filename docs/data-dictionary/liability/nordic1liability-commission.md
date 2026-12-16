# Nordic1Liability Commission

Underwriting authority limits apply to the nordic1liability commission; amounts above the limit go to a referral queue.
Finance reconciles the nordic1liability commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| liability ref | str | 10 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |

Owner: Operations team.
