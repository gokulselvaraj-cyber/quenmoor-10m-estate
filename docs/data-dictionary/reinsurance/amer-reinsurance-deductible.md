# Amer Reinsurance Deductible

Finance reconciles the amer reinsurance deductible totals against the ledger at the end of each period.
The amer reinsurance deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| reinsurance ref | str | 12 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| created by | str | 12 |
| country code | code | 2 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| insured name | str | 60 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
