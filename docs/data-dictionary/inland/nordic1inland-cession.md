# Nordic1Inland Cession

Every change to a nordic1inland cession is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1inland cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| inland ref | str | 16 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| country code | code | 2 |

Owner: Finance team.
