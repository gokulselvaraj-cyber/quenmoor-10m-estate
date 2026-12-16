# Emea1Storage Reconciliation

Every change to a emea1storage reconciliation is written to the audit table with the user id and a timestamp.
The emea1storage reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| storage ref | str | 10 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| line count | int | 5 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| peril code | code | 4 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| insured name | str | 60 |

Owner: Reinsurance team.
