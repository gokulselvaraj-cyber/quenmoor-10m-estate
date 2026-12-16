# Baltic Offshore Shipment

The baltic offshore shipment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic offshore shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| offshore ref | str | 12 |
| peril code | code | 4 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| insured name | str | 60 |
| priority | int | 3 |
| status code | code | 3 |
| net amount | dec | 15 |
| effective date | date | 8 |
| created ts | ts | 26 |

Owner: Finance team.
