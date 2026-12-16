# Baltic1Hull Journal

The baltic1hull journal is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1hull journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| hull ref | str | 16 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| line count | int | 5 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |

Owner: Claims team.
