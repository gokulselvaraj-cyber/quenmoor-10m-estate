# Gulf Hull Surveyor

Finance reconciles the gulf hull surveyor totals against the ledger at the end of each period.
Every change to a gulf hull surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| hull ref | str | 12 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| net amount | dec | 15 |

Owner: Claims team.
