# Gulf Offshore Depot

Every change to a gulf offshore depot is written to the audit table with the user id and a timestamp.
Every change to a gulf offshore depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| offshore ref | str | 12 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| status code | code | 3 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| effective date | date | 8 |
| line count | int | 5 |

Owner: Reinsurance team.
