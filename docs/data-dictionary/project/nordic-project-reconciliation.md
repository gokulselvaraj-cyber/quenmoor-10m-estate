# Nordic Project Reconciliation

Underwriting authority limits apply to the nordic project reconciliation; amounts above the limit go to a referral queue.
The nordic project reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| project ref | str | 16 |
| created by | str | 12 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| sum insured | dec | 15 |

Owner: Operations team.
