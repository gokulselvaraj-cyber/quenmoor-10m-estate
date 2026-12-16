# Amer Transit Shipment

The nightly batch picks up open amer transit shipment records and carries them into the bordereau extract.
The amer transit shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| transit ref | str | 16 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| net amount | dec | 15 |

Owner: Reinsurance team.
