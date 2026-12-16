# Iberia1Transit Voyage

Every change to a iberia1transit voyage is written to the audit table with the user id and a timestamp.
The iberia1transit voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| transit ref | str | 10 |
| tax amount | dec | 13 |
| status code | code | 3 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| priority | int | 3 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| currency code | code | 3 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |

Owner: Operations team.
