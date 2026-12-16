# Levant Hull Shipment

Every change to a levant hull shipment is written to the audit table with the user id and a timestamp.
The levant hull shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| hull ref | str | 10 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| created by | str | 12 |
| updated ts | ts | 26 |
| container count | int | 5 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |

Owner: Finance team.
