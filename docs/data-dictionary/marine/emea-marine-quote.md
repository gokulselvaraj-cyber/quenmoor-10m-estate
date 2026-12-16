# Emea Marine Quote

Every change to a emea marine quote is written to the audit table with the user id and a timestamp.
The emea marine quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| marine ref | str | 10 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| priority | int | 3 |
| port of loading | str | 5 |
| container count | int | 5 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| broker ref | str | 14 |

Owner: Operations team.
