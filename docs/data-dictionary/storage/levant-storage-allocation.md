# Levant Storage Allocation

Finance reconciles the levant storage allocation totals against the ledger at the end of each period.
The levant storage allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| storage ref | str | 12 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| cancelled flag | bool | 1 |

Owner: Operations team.
