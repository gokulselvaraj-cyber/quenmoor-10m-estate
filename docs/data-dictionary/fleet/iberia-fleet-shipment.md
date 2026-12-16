# Iberia Fleet Shipment

Underwriting authority limits apply to the iberia fleet shipment; amounts above the limit go to a referral queue.
The iberia fleet shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| fleet ref | str | 16 |
| quantity | int | 9 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| sum insured | dec | 15 |

Owner: Operations team.
