# Iberia Inland Quote

Finance reconciles the iberia inland quote totals against the ledger at the end of each period.
Every change to a iberia inland quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| inland ref | str | 12 |
| status code | code | 3 |
| container count | int | 5 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| insured name | str | 60 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| priority | int | 3 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
