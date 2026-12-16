# Nordic1Reinsurance Payment

Finance reconciles the nordic1reinsurance payment totals against the ledger at the end of each period.
Every change to a nordic1reinsurance payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| reinsurance ref | str | 10 |
| currency code | code | 3 |
| created by | str | 12 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| effective date | date | 8 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| tax amount | dec | 13 |

Owner: Operations team.
