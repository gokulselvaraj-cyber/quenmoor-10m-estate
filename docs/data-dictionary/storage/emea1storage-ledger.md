# Emea1Storage Ledger

Finance reconciles the emea1storage ledger totals against the ledger at the end of each period.
The emea1storage ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| storage ref | str | 16 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| container count | int | 5 |
| tax amount | dec | 13 |

Owner: Underwriting team.
