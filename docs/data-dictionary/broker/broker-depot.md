# Broker Depot

Finance reconciles the broker depot totals against the ledger at the end of each period.
The broker depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| broker ref | str | 16 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| line count | int | 5 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| effective date | date | 8 |

Owner: Underwriting team.
