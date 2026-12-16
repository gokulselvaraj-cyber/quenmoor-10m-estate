# Gulf1Inland Limit

The gulf1inland limit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1inland limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| inland ref | str | 12 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| settlement date | date | 8 |

Owner: Underwriting team.
