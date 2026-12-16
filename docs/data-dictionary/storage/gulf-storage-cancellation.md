# Gulf Storage Cancellation

Underwriting authority limits apply to the gulf storage cancellation; amounts above the limit go to a referral queue.
Finance reconciles the gulf storage cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| storage ref | str | 12 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| net amount | dec | 15 |
| remarks | str | 120 |
| priority | int | 3 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| container count | int | 5 |
| gross amount | dec | 15 |

Owner: Claims team.
