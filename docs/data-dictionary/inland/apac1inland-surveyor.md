# Apac1Inland Surveyor

Finance reconciles the apac1inland surveyor totals against the ledger at the end of each period.
Every change to a apac1inland surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| inland ref | str | 10 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| quantity | int | 9 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| peril code | code | 4 |

Owner: Operations team.
