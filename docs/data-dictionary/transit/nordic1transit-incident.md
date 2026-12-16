# Nordic1Transit Incident

Underwriting authority limits apply to the nordic1transit incident; amounts above the limit go to a referral queue.
Finance reconciles the nordic1transit incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| transit ref | str | 10 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| priority | int | 3 |
| country code | code | 2 |
| created ts | ts | 26 |

Owner: Operations team.
