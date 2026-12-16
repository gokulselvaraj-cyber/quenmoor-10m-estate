# Amer Broker Bordereau

Underwriting authority limits apply to the amer broker bordereau; amounts above the limit go to a referral queue.
Every change to a amer broker bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| broker ref | str | 12 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| priority | int | 3 |
| cargo class | code | 4 |
| expiry date | date | 8 |

Owner: Finance team.
