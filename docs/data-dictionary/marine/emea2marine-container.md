# Emea2Marine Container

Every change to a emea2marine container is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2marine container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| marine ref | str | 12 |
| effective date | date | 8 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| quantity | int | 9 |
| net amount | dec | 15 |
| contact email | str | 80 |

Owner: Finance team.
