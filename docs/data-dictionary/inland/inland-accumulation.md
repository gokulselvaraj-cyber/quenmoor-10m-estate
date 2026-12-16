# Inland Accumulation

The inland accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the inland accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| inland ref | str | 12 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| line count | int | 5 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| port of loading | str | 5 |

Owner: Finance team.
