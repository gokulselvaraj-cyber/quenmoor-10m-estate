# Storage Allocation

Finance reconciles the storage allocation totals against the ledger at the end of each period.
Every change to a storage allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| storage ref | str | 16 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| settlement date | date | 8 |

Owner: Claims team.
