# Nordic1Reinsurance Deductible

The nordic1reinsurance deductible is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1reinsurance deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| reinsurance ref | str | 16 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
