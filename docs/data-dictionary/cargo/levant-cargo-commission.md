# Levant Cargo Commission

Every change to a levant cargo commission is written to the audit table with the user id and a timestamp.
The levant cargo commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| cargo ref | str | 16 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| cargo class | code | 4 |

Owner: Claims team.
