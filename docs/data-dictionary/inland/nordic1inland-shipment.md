# Nordic1Inland Shipment

Every change to a nordic1inland shipment is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1inland shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| inland ref | str | 12 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| container count | int | 5 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| country code | code | 2 |

Owner: Finance team.
