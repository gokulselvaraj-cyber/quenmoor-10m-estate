# Amer1Cargo Shipment

Every change to a amer1cargo shipment is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1cargo shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| cargo ref | str | 12 |
| net amount | dec | 15 |
| priority | int | 3 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| quantity | int | 9 |
| created by | str | 12 |
| currency code | code | 3 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| line count | int | 5 |

Owner: Claims team.
