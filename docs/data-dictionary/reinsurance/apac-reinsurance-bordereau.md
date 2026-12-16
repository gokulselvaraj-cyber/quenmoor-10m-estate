# Apac Reinsurance Bordereau

Every change to a apac reinsurance bordereau is written to the audit table with the user id and a timestamp.
Every change to a apac reinsurance bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| reinsurance ref | str | 10 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| line count | int | 5 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| country code | code | 2 |
| updated ts | ts | 26 |

Owner: Operations team.
