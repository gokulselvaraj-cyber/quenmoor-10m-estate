# Storage Container

Finance reconciles the storage container totals against the ledger at the end of each period.
Underwriting authority limits apply to the storage container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| storage ref | str | 10 |
| expiry date | date | 8 |
| created by | str | 12 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| treaty ref | str | 12 |

Owner: Underwriting team.
