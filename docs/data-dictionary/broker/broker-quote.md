# Broker Quote

Finance reconciles the broker quote totals against the ledger at the end of each period.
The broker quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| broker ref | str | 12 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| priority | int | 3 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| net amount | dec | 15 |

Owner: Claims team.
