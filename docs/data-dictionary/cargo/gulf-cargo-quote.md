# Gulf Cargo Quote

The nightly batch picks up open gulf cargo quote records and carries them into the bordereau extract.
Every change to a gulf cargo quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| cargo ref | str | 10 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| container count | int | 5 |
| net amount | dec | 15 |
| country code | code | 2 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| remarks | str | 120 |

Owner: Reinsurance team.
