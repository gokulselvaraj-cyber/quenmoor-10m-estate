# Amer1Offshore Shipment

Finance reconciles the amer1offshore shipment totals against the ledger at the end of each period.
The nightly batch picks up open amer1offshore shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| offshore ref | str | 10 |
| line count | int | 5 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| container count | int | 5 |
| gross amount | dec | 15 |
| expiry date | date | 8 |

Owner: Operations team.
