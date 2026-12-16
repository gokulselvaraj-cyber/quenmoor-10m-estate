# Amer Reinsurance Shipment

Underwriting authority limits apply to the amer reinsurance shipment; amounts above the limit go to a referral queue.
The amer reinsurance shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| reinsurance ref | str | 12 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| created by | str | 12 |
| container count | int | 5 |
| priority | int | 3 |

Owner: Finance team.
