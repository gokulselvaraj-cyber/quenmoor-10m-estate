# Nordic1Broker Incident

Every change to a nordic1broker incident is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1broker incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| broker ref | str | 16 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| created by | str | 12 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| vessel name | str | 40 |

Owner: Finance team.
