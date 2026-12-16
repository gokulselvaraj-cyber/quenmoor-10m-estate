# Gulf Marine Currency

The nightly batch picks up open gulf marine currency records and carries them into the bordereau extract.
The gulf marine currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| marine ref | str | 10 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| status code | code | 3 |
| gross amount | dec | 15 |
| country code | code | 2 |
| port of discharge | str | 5 |

Owner: Operations team.
