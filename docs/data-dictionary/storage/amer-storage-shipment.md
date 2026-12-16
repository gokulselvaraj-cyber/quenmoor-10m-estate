# Amer Storage Shipment

Underwriting authority limits apply to the amer storage shipment; amounts above the limit go to a referral queue.
Every change to a amer storage shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| storage ref | str | 10 |
| contact email | str | 80 |
| cargo class | code | 4 |
| line count | int | 5 |
| lien flag | bool | 1 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| settlement date | date | 8 |

Owner: Operations team.
