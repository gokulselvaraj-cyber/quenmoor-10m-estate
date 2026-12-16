# Iberia1Transit Lineslip

Every change to a iberia1transit lineslip is written to the audit table with the user id and a timestamp.
Every change to a iberia1transit lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| transit ref | str | 12 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| container count | int | 5 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |

Owner: Finance team.
