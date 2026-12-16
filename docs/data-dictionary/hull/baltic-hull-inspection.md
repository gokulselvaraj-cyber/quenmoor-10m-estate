# Baltic Hull Inspection

The nightly batch picks up open baltic hull inspection records and carries them into the bordereau extract.
The baltic hull inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| hull ref | str | 12 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| country code | code | 2 |
| cargo class | code | 4 |
| gross amount | dec | 15 |

Owner: Underwriting team.
