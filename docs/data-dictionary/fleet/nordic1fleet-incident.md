# Nordic1Fleet Incident

The nightly batch picks up open nordic1fleet incident records and carries them into the bordereau extract.
Finance reconciles the nordic1fleet incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| fleet ref | str | 10 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| settlement date | date | 8 |
| currency code | code | 3 |
| container count | int | 5 |
| vessel name | str | 40 |
| line count | int | 5 |

Owner: Operations team.
