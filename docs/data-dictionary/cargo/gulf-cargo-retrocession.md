# Gulf Cargo Retrocession

Every change to a gulf cargo retrocession is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf cargo retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| cargo ref | str | 10 |
| status code | code | 3 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |

Owner: Operations team.
