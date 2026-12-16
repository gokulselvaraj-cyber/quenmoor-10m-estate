# Apac Fleet Accumulation

Every change to a apac fleet accumulation is written to the audit table with the user id and a timestamp.
Every change to a apac fleet accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| fleet ref | str | 10 |
| effective date | date | 8 |
| contact email | str | 80 |
| peril code | code | 4 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| priority | int | 3 |
| container count | int | 5 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| country code | code | 2 |
| settlement date | date | 8 |
| created by | str | 12 |

Owner: Finance team.
