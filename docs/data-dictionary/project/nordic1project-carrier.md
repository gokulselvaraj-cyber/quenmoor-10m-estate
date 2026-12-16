# Nordic1Project Carrier

Finance reconciles the nordic1project carrier totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1project carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| project ref | str | 12 |
| currency code | code | 3 |
| net amount | dec | 15 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| priority | int | 3 |
| updated ts | ts | 26 |

Owner: Operations team.
