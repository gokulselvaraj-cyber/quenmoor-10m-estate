# Apac1Marine Clause

Every change to a apac1marine clause is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1marine clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| marine ref | str | 10 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Underwriting team.
