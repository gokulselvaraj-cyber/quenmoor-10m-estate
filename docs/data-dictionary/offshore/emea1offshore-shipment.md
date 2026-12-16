# Emea1Offshore Shipment

The emea1offshore shipment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1offshore shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| offshore ref | str | 16 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| created by | str | 12 |
| expiry date | date | 8 |
| peril code | code | 4 |

Owner: Reinsurance team.
