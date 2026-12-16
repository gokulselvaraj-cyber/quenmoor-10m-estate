# Apac Hull Adjuster

Every change to a apac hull adjuster is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac hull adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| hull ref | str | 16 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| settlement date | date | 8 |

Owner: Operations team.
