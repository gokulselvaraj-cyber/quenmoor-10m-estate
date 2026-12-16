# Amer Hull Shipment

Every change to a amer hull shipment is written to the audit table with the user id and a timestamp.
The amer hull shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| hull ref | str | 12 |
| peril code | code | 4 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| cargo class | code | 4 |

Owner: Underwriting team.
