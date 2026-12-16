# Baltic Marine Shipment

Every change to a baltic marine shipment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic marine shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| marine ref | str | 16 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| approved flag | bool | 1 |

Owner: Finance team.
