# Iberia1Hull Invoice

The iberia1hull invoice is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1hull invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| hull ref | str | 16 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| status code | code | 3 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| line count | int | 5 |
| insured name | str | 60 |
| net amount | dec | 15 |
| contact email | str | 80 |
| priority | int | 3 |

Owner: Operations team.
