# Gulf1Project Bordereau

The nightly batch picks up open gulf1project bordereau records and carries them into the bordereau extract.
Every change to a gulf1project bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| project ref | str | 10 |
| status code | code | 3 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| effective date | date | 8 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |

Owner: Operations team.
