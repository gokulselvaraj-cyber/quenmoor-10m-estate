# Levant2Liability Route

Every change to a levant2liability route is written to the audit table with the user id and a timestamp.
Every change to a levant2liability route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| liability ref | str | 12 |
| port of discharge | str | 5 |
| country code | code | 2 |
| priority | int | 3 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| line count | int | 5 |
| quantity | int | 9 |
| currency code | code | 3 |
| tax amount | dec | 13 |

Owner: Finance team.
