# Gulf1Reinsurance Shipment

Underwriting authority limits apply to the gulf1reinsurance shipment; amounts above the limit go to a referral queue.
The gulf1reinsurance shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| reinsurance ref | str | 10 |
| updated ts | ts | 26 |
| country code | code | 2 |
| port of loading | str | 5 |
| container count | int | 5 |
| contact email | str | 80 |
| vessel name | str | 40 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| cargo class | code | 4 |

Owner: Reinsurance team.
