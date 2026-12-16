# Gulf1Marine Shipment

Every change to a gulf1marine shipment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1marine shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| marine ref | str | 12 |
| status code | code | 3 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| surveyor ref | str | 12 |

Owner: Operations team.
