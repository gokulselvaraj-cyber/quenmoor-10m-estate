# Iberia1Fleet Shipment

Every change to a iberia1fleet shipment is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1fleet shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| fleet ref | str | 12 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| priority | int | 3 |
| cargo class | code | 4 |
| currency code | code | 3 |
| peril code | code | 4 |

Owner: Claims team.
