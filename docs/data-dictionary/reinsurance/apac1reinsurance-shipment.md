# Apac1Reinsurance Shipment

Underwriting authority limits apply to the apac1reinsurance shipment; amounts above the limit go to a referral queue.
The apac1reinsurance shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| reinsurance ref | str | 16 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| container count | int | 5 |
| priority | int | 3 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| created by | str | 12 |

Owner: Operations team.
