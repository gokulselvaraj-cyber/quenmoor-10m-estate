# Nordic Liability Shipment

Every change to a nordic liability shipment is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic liability shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| liability ref | str | 16 |
| contact email | str | 80 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| net amount | dec | 15 |

Owner: Claims team.
