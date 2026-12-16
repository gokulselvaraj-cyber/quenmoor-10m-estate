# Iberia1Offshore Warranty

Every change to a iberia1offshore warranty is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1offshore warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| offshore ref | str | 12 |
| priority | int | 3 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Operations team.
