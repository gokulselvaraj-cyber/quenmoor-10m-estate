# Reinsurance Coverage

Finance reconciles the reinsurance coverage totals against the ledger at the end of each period.
The reinsurance coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| reinsurance ref | str | 12 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| settlement date | date | 8 |
| effective date | date | 8 |
| priority | int | 3 |
| created by | str | 12 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| status code | code | 3 |
| treaty ref | str | 12 |

Owner: Underwriting team.
