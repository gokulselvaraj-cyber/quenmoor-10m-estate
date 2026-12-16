# Nordic Cargo Cession

Underwriting authority limits apply to the nordic cargo cession; amounts above the limit go to a referral queue.
Finance reconciles the nordic cargo cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| cargo ref | str | 12 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| created by | str | 12 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| line count | int | 5 |

Owner: Finance team.
