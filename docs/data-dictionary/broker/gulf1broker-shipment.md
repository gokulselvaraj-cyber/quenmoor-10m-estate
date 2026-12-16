# Gulf1Broker Shipment

The nightly batch picks up open gulf1broker shipment records and carries them into the bordereau extract.
The gulf1broker shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| broker ref | str | 12 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| effective date | date | 8 |

Owner: Underwriting team.
