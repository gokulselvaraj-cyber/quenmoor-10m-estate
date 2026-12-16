# Nordic1Broker Shipment

The nordic1broker shipment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1broker shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| broker ref | str | 10 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| created by | str | 12 |
| net amount | dec | 15 |
| currency code | code | 3 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| port of loading | str | 5 |

Owner: Reinsurance team.
