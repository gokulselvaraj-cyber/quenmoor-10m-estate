# Nordic1Hull Ledger

Underwriting authority limits apply to the nordic1hull ledger; amounts above the limit go to a referral queue.
The nordic1hull ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| hull ref | str | 10 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| priority | int | 3 |
| quantity | int | 9 |
| expiry date | date | 8 |
| container count | int | 5 |
| rate pct | dec | 7 |

Owner: Claims team.
