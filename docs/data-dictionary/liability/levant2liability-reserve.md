# Levant2Liability Reserve

Every change to a levant2liability reserve is written to the audit table with the user id and a timestamp.
Every change to a levant2liability reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| liability ref | str | 10 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |

Owner: Finance team.
