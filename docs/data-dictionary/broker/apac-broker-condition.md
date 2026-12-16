# Apac Broker Condition

Every change to a apac broker condition is written to the audit table with the user id and a timestamp.
Every change to a apac broker condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| broker ref | str | 16 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| quantity | int | 9 |
| settlement date | date | 8 |
| priority | int | 3 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| created by | str | 12 |
| currency code | code | 3 |
| port of loading | str | 5 |

Owner: Claims team.
