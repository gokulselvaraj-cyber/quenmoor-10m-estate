# Baltic1Liability Exposure

Every change to a baltic1liability exposure is written to the audit table with the user id and a timestamp.
The baltic1liability exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| liability ref | str | 10 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
