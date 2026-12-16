# Apac Offshore Shipment

The apac offshore shipment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac offshore shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| offshore ref | str | 10 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
