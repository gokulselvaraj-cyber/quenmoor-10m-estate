# Apac1Fleet Slip

Every change to a apac1fleet slip is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1fleet slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| fleet ref | str | 10 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| country code | code | 2 |
| remarks | str | 120 |
| status code | code | 3 |
| effective date | date | 8 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |

Owner: Claims team.
