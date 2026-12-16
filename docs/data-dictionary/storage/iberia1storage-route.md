# Iberia1Storage Route

Every change to a iberia1storage route is written to the audit table with the user id and a timestamp.
Every change to a iberia1storage route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| storage ref | str | 16 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| country code | code | 2 |
| settlement date | date | 8 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| container count | int | 5 |
| insured name | str | 60 |
| line count | int | 5 |
| effective date | date | 8 |
| contact email | str | 80 |

Owner: Finance team.
