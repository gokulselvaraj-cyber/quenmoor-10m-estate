# Gulf1Cargo Shipment

The gulf1cargo shipment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1cargo shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| cargo ref | str | 10 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| line count | int | 5 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| priority | int | 3 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| status code | code | 3 |

Owner: Operations team.
