# Levant Cargo Manifest

Finance reconciles the levant cargo manifest totals against the ledger at the end of each period.
The levant cargo manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| cargo ref | str | 16 |
| vessel name | str | 40 |
| remarks | str | 120 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| container count | int | 5 |
| net amount | dec | 15 |

Owner: Operations team.
