# Levant2Cargo Shipment

The levant2cargo shipment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2cargo shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| cargo ref | str | 16 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| container count | int | 5 |
| status code | code | 3 |
| quantity | int | 9 |
| priority | int | 3 |
| contact email | str | 80 |
| broker ref | str | 14 |

Owner: Reinsurance team.
