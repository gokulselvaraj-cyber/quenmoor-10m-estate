# Emea1Fleet Shipment

Finance reconciles the emea1fleet shipment totals against the ledger at the end of each period.
The emea1fleet shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| fleet ref | str | 10 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| effective date | date | 8 |

Owner: Reinsurance team.
