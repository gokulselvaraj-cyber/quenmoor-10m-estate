# Iberia1Inland Premium

Finance reconciles the iberia1inland premium totals against the ledger at the end of each period.
Every change to a iberia1inland premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| inland ref | str | 12 |
| contact email | str | 80 |
| created by | str | 12 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| priority | int | 3 |
| surveyor ref | str | 12 |

Owner: Finance team.
