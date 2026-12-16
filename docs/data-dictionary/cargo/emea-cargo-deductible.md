# Emea Cargo Deductible

Finance reconciles the emea cargo deductible totals against the ledger at the end of each period.
Every change to a emea cargo deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| cargo ref | str | 10 |
| effective date | date | 8 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| status code | code | 3 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Finance team.
