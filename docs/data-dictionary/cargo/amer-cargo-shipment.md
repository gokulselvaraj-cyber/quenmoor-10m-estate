# Amer Cargo Shipment

Every change to a amer cargo shipment is written to the audit table with the user id and a timestamp.
Finance reconciles the amer cargo shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| cargo ref | str | 12 |
| status code | code | 3 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| contact email | str | 80 |
| cargo class | code | 4 |

Owner: Claims team.
