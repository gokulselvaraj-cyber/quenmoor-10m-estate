# Gulf1Hull Certificate

Every change to a gulf1hull certificate is written to the audit table with the user id and a timestamp.
The gulf1hull certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| hull ref | str | 10 |
| contact email | str | 80 |
| created by | str | 12 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| peril code | code | 4 |
| priority | int | 3 |
| approved flag | bool | 1 |

Owner: Claims team.
