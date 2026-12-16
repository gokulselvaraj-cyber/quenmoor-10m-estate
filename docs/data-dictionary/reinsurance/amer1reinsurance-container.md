# Amer1Reinsurance Container

Finance reconciles the amer1reinsurance container totals against the ledger at the end of each period.
The amer1reinsurance container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| reinsurance ref | str | 16 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| quantity | int | 9 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| remarks | str | 120 |

Owner: Claims team.
