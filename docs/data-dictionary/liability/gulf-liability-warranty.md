# Gulf Liability Warranty

Every change to a gulf liability warranty is written to the audit table with the user id and a timestamp.
The gulf liability warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| liability ref | str | 12 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| line count | int | 5 |
| rate pct | dec | 7 |
| container count | int | 5 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| peril code | code | 4 |

Owner: Claims team.
