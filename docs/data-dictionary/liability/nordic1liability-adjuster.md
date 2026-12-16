# Nordic1Liability Adjuster

Every change to a nordic1liability adjuster is written to the audit table with the user id and a timestamp.
Every change to a nordic1liability adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| liability ref | str | 12 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| peril code | code | 4 |
| status code | code | 3 |
| priority | int | 3 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| created by | str | 12 |
| insured name | str | 60 |

Owner: Claims team.
