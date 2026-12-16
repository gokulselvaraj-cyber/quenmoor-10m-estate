# Nordic Hull Shipment

Every change to a nordic hull shipment is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic hull shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| hull ref | str | 12 |
| line count | int | 5 |
| treaty ref | str | 12 |
| country code | code | 2 |
| remarks | str | 120 |
| peril code | code | 4 |
| priority | int | 3 |
| effective date | date | 8 |
| cargo class | code | 4 |

Owner: Finance team.
