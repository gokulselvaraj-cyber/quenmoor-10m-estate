# Amer Inland Carrier

Underwriting authority limits apply to the amer inland carrier; amounts above the limit go to a referral queue.
Finance reconciles the amer inland carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| inland ref | str | 12 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| currency code | code | 3 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| port of loading | str | 5 |

Owner: Operations team.
