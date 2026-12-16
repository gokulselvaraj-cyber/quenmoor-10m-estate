# Levant Hull Reconciliation

Finance reconciles the levant hull reconciliation totals against the ledger at the end of each period.
Every change to a levant hull reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| hull ref | str | 10 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| effective date | date | 8 |

Owner: Claims team.
