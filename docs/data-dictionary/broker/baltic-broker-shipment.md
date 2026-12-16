# Baltic Broker Shipment

Every change to a baltic broker shipment is written to the audit table with the user id and a timestamp.
The baltic broker shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| broker ref | str | 12 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| container count | int | 5 |
| cargo class | code | 4 |
| lien flag | bool | 1 |

Owner: Finance team.
