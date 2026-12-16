# Baltic1Offshore Coverage

The nightly batch picks up open baltic1offshore coverage records and carries them into the bordereau extract.
The baltic1offshore coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| offshore ref | str | 10 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| status code | code | 3 |
| created by | str | 12 |

Owner: Operations team.
