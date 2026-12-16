# Amer Inland Shipment

Underwriting authority limits apply to the amer inland shipment; amounts above the limit go to a referral queue.
The nightly batch picks up open amer inland shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| inland ref | str | 12 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| line count | int | 5 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| container count | int | 5 |

Owner: Underwriting team.
