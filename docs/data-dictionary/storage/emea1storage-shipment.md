# Emea1Storage Shipment

Finance reconciles the emea1storage shipment totals against the ledger at the end of each period.
Every change to a emea1storage shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| storage ref | str | 12 |
| line count | int | 5 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |

Owner: Operations team.
