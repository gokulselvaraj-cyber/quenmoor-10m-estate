# Emea1Reinsurance Reserve

Finance reconciles the emea1reinsurance reserve totals against the ledger at the end of each period.
The emea1reinsurance reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| reinsurance ref | str | 12 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| expiry date | date | 8 |

Owner: Operations team.
