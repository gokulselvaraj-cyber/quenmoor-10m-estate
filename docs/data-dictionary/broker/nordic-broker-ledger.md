# Nordic Broker Ledger

Finance reconciles the nordic broker ledger totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic broker ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| broker ref | str | 12 |
| priority | int | 3 |
| status code | code | 3 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| container count | int | 5 |
| updated ts | ts | 26 |
| created by | str | 12 |
| quantity | int | 9 |
| currency code | code | 3 |

Owner: Underwriting team.
