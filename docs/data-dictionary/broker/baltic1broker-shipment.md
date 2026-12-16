# Baltic1Broker Shipment

Finance reconciles the baltic1broker shipment totals against the ledger at the end of each period.
The baltic1broker shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| broker ref | str | 10 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| remarks | str | 120 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| peril code | code | 4 |
| contact email | str | 80 |
| effective date | date | 8 |

Owner: Reinsurance team.
