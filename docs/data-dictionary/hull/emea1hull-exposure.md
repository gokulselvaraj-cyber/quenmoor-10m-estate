# Emea1Hull Exposure

The emea1hull exposure is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1hull exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| hull ref | str | 12 |
| broker ref | str | 14 |
| created by | str | 12 |
| country code | code | 2 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |

Owner: Operations team.
