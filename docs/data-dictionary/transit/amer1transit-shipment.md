# Amer1Transit Shipment

The amer1transit shipment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1transit shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| transit ref | str | 12 |
| currency code | code | 3 |
| created by | str | 12 |
| net amount | dec | 15 |
| contact email | str | 80 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Operations team.
