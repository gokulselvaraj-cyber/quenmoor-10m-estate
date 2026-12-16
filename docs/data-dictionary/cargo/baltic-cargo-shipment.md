# Baltic Cargo Shipment

The baltic cargo shipment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic cargo shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| cargo ref | str | 16 |
| quantity | int | 9 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| container count | int | 5 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| port of loading | str | 5 |

Owner: Claims team.
