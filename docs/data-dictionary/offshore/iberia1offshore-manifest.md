# Iberia1Offshore Manifest

The iberia1offshore manifest is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1offshore manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| offshore ref | str | 12 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| created by | str | 12 |
| container count | int | 5 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| peril code | code | 4 |
| country code | code | 2 |
| line count | int | 5 |

Owner: Operations team.
