# Gulf1Reinsurance Exposure

Every change to a gulf1reinsurance exposure is written to the audit table with the user id and a timestamp.
Every change to a gulf1reinsurance exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| reinsurance ref | str | 10 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| effective date | date | 8 |
| priority | int | 3 |
| gross amount | dec | 15 |
| line count | int | 5 |
| cargo class | code | 4 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
