# Nordic Project Statement

The nightly batch picks up open nordic project statement records and carries them into the bordereau extract.
Every change to a nordic project statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| project ref | str | 10 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| status code | code | 3 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| effective date | date | 8 |
| line count | int | 5 |
| created by | str | 12 |
| tax amount | dec | 13 |

Owner: Claims team.
