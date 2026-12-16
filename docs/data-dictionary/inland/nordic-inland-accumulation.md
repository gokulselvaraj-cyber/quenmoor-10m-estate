# Nordic Inland Accumulation

Underwriting authority limits apply to the nordic inland accumulation; amounts above the limit go to a referral queue.
Finance reconciles the nordic inland accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| inland ref | str | 16 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| country code | code | 2 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| tax amount | dec | 13 |

Owner: Finance team.
