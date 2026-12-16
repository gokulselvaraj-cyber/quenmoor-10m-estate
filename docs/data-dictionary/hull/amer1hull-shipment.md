# Amer1Hull Shipment

The amer1hull shipment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1hull shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| hull ref | str | 12 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |

Owner: Claims team.
