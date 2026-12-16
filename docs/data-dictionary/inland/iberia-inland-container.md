# Iberia Inland Container

Every change to a iberia inland container is written to the audit table with the user id and a timestamp.
Every change to a iberia inland container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| inland ref | str | 16 |
| country code | code | 2 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| net amount | dec | 15 |
| contact email | str | 80 |
| quantity | int | 9 |
| created by | str | 12 |
| status code | code | 3 |

Owner: Finance team.
