# Baltic Storage Reconciliation

Finance reconciles the baltic storage reconciliation totals against the ledger at the end of each period.
Every change to a baltic storage reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| storage ref | str | 16 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| priority | int | 3 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
