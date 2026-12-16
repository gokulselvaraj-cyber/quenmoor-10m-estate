# Gulf Reinsurance Coverage

Finance reconciles the gulf reinsurance coverage totals against the ledger at the end of each period.
The gulf reinsurance coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| reinsurance ref | str | 16 |
| settlement date | date | 8 |
| container count | int | 5 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| currency code | code | 3 |

Owner: Claims team.
