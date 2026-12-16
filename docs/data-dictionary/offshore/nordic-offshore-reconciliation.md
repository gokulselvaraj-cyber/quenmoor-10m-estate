# Nordic Offshore Reconciliation

Finance reconciles the nordic offshore reconciliation totals against the ledger at the end of each period.
The nightly batch picks up open nordic offshore reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| offshore ref | str | 10 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| line count | int | 5 |
| expiry date | date | 8 |
| status code | code | 3 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| treaty ref | str | 12 |

Owner: Claims team.
