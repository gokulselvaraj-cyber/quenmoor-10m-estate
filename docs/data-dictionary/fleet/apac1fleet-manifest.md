# Apac1Fleet Manifest

Every change to a apac1fleet manifest is written to the audit table with the user id and a timestamp.
Every change to a apac1fleet manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| fleet ref | str | 16 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| contact email | str | 80 |
| status code | code | 3 |
| priority | int | 3 |
| gross amount | dec | 15 |

Owner: Operations team.
