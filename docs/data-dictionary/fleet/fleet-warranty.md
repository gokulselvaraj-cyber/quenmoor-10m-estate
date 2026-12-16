# Fleet Warranty

Every change to a fleet warranty is written to the audit table with the user id and a timestamp.
Every change to a fleet warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| fleet ref | str | 10 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| insured name | str | 60 |

Owner: Operations team.
