# Levant Hull Clause

The nightly batch picks up open levant hull clause records and carries them into the bordereau extract.
Finance reconciles the levant hull clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| hull ref | str | 12 |
| priority | int | 3 |
| contact email | str | 80 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Finance team.
