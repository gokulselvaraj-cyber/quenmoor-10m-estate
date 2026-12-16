# Liability Allocation

Underwriting authority limits apply to the liability allocation; amounts above the limit go to a referral queue.
Every change to a liability allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| liability ref | str | 12 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| quantity | int | 9 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| container count | int | 5 |

Owner: Operations team.
