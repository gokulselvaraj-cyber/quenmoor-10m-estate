# Emea1Offshore Container

Underwriting authority limits apply to the emea1offshore container; amounts above the limit go to a referral queue.
Every change to a emea1offshore container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| offshore ref | str | 12 |
| voyage ref | str | 16 |
| line count | int | 5 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| container count | int | 5 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| insured name | str | 60 |
| contact email | str | 80 |

Owner: Operations team.
