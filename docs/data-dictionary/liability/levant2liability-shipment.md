# Levant2Liability Shipment

The levant2liability shipment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2liability shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| liability ref | str | 12 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
