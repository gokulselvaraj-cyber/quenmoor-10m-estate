# Iberia1Hull Payment

Every change to a iberia1hull payment is written to the audit table with the user id and a timestamp.
Every change to a iberia1hull payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| hull ref | str | 16 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| container count | int | 5 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| created by | str | 12 |
| expiry date | date | 8 |

Owner: Finance team.
