# Nordic Transit Deductible

Every change to a nordic transit deductible is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic transit deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| transit ref | str | 10 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| line count | int | 5 |

Owner: Claims team.
