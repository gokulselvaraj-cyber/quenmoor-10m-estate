# Emea Broker Document

Finance reconciles the emea broker document totals against the ledger at the end of each period.
The emea broker document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| broker ref | str | 16 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| priority | int | 3 |

Owner: Operations team.
