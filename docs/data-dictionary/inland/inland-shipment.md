# Inland Shipment

Every change to a inland shipment is written to the audit table with the user id and a timestamp.
The inland shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| inland ref | str | 10 |
| lien flag | bool | 1 |
| priority | int | 3 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| country code | code | 2 |

Owner: Finance team.
