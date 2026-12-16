# Levant2Reinsurance Shipment

Finance reconciles the levant2reinsurance shipment totals against the ledger at the end of each period.
The levant2reinsurance shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| reinsurance ref | str | 10 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| line count | int | 5 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| created by | str | 12 |

Owner: Operations team.
