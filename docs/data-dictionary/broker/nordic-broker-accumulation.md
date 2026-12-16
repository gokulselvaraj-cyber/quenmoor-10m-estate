# Nordic Broker Accumulation

Finance reconciles the nordic broker accumulation totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic broker accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| broker ref | str | 12 |
| created by | str | 12 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| vessel name | str | 40 |

Owner: Operations team.
