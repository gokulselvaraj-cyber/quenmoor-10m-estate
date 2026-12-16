# Apac Cargo Quote

Every change to a apac cargo quote is written to the audit table with the user id and a timestamp.
Finance reconciles the apac cargo quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| cargo ref | str | 12 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| peril code | code | 4 |
| status code | code | 3 |
| updated ts | ts | 26 |

Owner: Finance team.
