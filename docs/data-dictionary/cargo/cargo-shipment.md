# Cargo Shipment

Every change to a cargo shipment is written to the audit table with the user id and a timestamp.
The cargo shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| cargo ref | str | 16 |
| lien flag | bool | 1 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| remarks | str | 120 |

Owner: Underwriting team.
