# Gulf1Reinsurance Lineslip

Finance reconciles the gulf1reinsurance lineslip totals against the ledger at the end of each period.
Every change to a gulf1reinsurance lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| reinsurance ref | str | 12 |
| quantity | int | 9 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| line count | int | 5 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Operations team.
