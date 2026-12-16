# Amer1Reinsurance Shipment

Underwriting authority limits apply to the amer1reinsurance shipment; amounts above the limit go to a referral queue.
The amer1reinsurance shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| reinsurance ref | str | 12 |
| status code | code | 3 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| currency code | code | 3 |
| created by | str | 12 |
| remarks | str | 120 |
| net amount | dec | 15 |

Owner: Underwriting team.
