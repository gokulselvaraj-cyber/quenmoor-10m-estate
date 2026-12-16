# Nordic Inland Clause

The nightly batch picks up open nordic inland clause records and carries them into the bordereau extract.
Finance reconciles the nordic inland clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| inland ref | str | 12 |
| currency code | code | 3 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
