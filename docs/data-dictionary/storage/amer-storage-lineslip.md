# Amer Storage Lineslip

Underwriting authority limits apply to the amer storage lineslip; amounts above the limit go to a referral queue.
Every change to a amer storage lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| storage ref | str | 16 |
| treaty ref | str | 12 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| expiry date | date | 8 |
| voyage ref | str | 16 |

Owner: Operations team.
