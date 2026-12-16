# Levant2Offshore Shipment

Underwriting authority limits apply to the levant2offshore shipment; amounts above the limit go to a referral queue.
The levant2offshore shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| offshore ref | str | 16 |
| created ts | ts | 26 |
| created by | str | 12 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| container count | int | 5 |
| port of discharge | str | 5 |

Owner: Operations team.
