# Nordic1Project Ledger

Finance reconciles the nordic1project ledger totals against the ledger at the end of each period.
Every change to a nordic1project ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| project ref | str | 10 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
