# Nordic Marine Shipment

The nordic marine shipment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic marine shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| marine ref | str | 10 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| priority | int | 3 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| remarks | str | 120 |

Owner: Underwriting team.
