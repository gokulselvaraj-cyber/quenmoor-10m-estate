# Nordic Inland Condition

Underwriting authority limits apply to the nordic inland condition; amounts above the limit go to a referral queue.
Finance reconciles the nordic inland condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| inland ref | str | 10 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| line count | int | 5 |

Owner: Claims team.
