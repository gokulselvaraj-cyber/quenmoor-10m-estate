# Apac Liability Shipment

Finance reconciles the apac liability shipment totals against the ledger at the end of each period.
Every change to a apac liability shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| liability ref | str | 10 |
| contact email | str | 80 |
| status code | code | 3 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| container count | int | 5 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
