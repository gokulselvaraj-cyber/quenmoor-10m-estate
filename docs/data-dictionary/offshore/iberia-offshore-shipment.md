# Iberia Offshore Shipment

The nightly batch picks up open iberia offshore shipment records and carries them into the bordereau extract.
Every change to a iberia offshore shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| offshore ref | str | 10 |
| status code | code | 3 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| broker ref | str | 14 |

Owner: Reinsurance team.
