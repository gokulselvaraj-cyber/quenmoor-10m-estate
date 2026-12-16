# Iberia Marine Instalment

Underwriting authority limits apply to the iberia marine instalment; amounts above the limit go to a referral queue.
Every change to a iberia marine instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| marine ref | str | 16 |
| net amount | dec | 15 |
| container count | int | 5 |
| country code | code | 2 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| contact email | str | 80 |

Owner: Operations team.
