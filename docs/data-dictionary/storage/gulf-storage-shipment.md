# Gulf Storage Shipment

The gulf storage shipment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf storage shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| storage ref | str | 12 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| cargo class | code | 4 |
| created by | str | 12 |
| status code | code | 3 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| created ts | ts | 26 |
| effective date | date | 8 |

Owner: Claims team.
