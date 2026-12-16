# Amer1Fleet Document

Every change to a amer1fleet document is written to the audit table with the user id and a timestamp.
Every change to a amer1fleet document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| fleet ref | str | 12 |
| broker ref | str | 14 |
| container count | int | 5 |
| line count | int | 5 |
| currency code | code | 3 |
| created by | str | 12 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |

Owner: Finance team.
