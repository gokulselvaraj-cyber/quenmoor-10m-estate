# Baltic1Fleet Cancellation

The nightly batch picks up open baltic1fleet cancellation records and carries them into the bordereau extract.
Every change to a baltic1fleet cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| fleet ref | str | 10 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| country code | code | 2 |
| gross amount | dec | 15 |
| peril code | code | 4 |

Owner: Claims team.
