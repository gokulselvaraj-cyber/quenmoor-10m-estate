# Nordic1Reinsurance Coverage

Finance reconciles the nordic1reinsurance coverage totals against the ledger at the end of each period.
The nordic1reinsurance coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| reinsurance ref | str | 16 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| effective date | date | 8 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
