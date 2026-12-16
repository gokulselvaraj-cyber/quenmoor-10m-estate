# Gulf1Broker Carrier

Every change to a gulf1broker carrier is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1broker carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| broker ref | str | 10 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| settlement date | date | 8 |

Owner: Claims team.
