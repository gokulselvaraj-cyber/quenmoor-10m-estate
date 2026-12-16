# Apac Marine Hold

Every change to a apac marine hold is written to the audit table with the user id and a timestamp.
Finance reconciles the apac marine hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| marine ref | str | 16 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| status code | code | 3 |
| gross amount | dec | 15 |
| country code | code | 2 |
| net amount | dec | 15 |

Owner: Finance team.
