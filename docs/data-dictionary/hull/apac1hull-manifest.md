# Apac1Hull Manifest

The nightly batch picks up open apac1hull manifest records and carries them into the bordereau extract.
Every change to a apac1hull manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| hull ref | str | 16 |
| created by | str | 12 |
| priority | int | 3 |
| vessel name | str | 40 |
| container count | int | 5 |
| port of loading | str | 5 |
| currency code | code | 3 |
| status code | code | 3 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Finance team.
