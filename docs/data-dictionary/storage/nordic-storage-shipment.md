# Nordic Storage Shipment

The nordic storage shipment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic storage shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| storage ref | str | 12 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
