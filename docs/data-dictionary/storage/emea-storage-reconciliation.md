# Emea Storage Reconciliation

Every change to a emea storage reconciliation is written to the audit table with the user id and a timestamp.
Finance reconciles the emea storage reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| storage ref | str | 16 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| remarks | str | 120 |
| currency code | code | 3 |
| tax amount | dec | 13 |

Owner: Claims team.
