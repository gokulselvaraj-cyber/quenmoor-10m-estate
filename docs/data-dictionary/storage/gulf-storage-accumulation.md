# Gulf Storage Accumulation

Finance reconciles the gulf storage accumulation totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf storage accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| storage ref | str | 16 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| container count | int | 5 |
| country code | code | 2 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| approved flag | bool | 1 |

Owner: Operations team.
