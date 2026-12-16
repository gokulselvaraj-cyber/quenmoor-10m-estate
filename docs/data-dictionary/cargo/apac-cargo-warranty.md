# Apac Cargo Warranty

The apac cargo warranty is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac cargo warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| cargo ref | str | 12 |
| created ts | ts | 26 |
| status code | code | 3 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| cargo class | code | 4 |
| priority | int | 3 |
| remarks | str | 120 |
| line count | int | 5 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| created by | str | 12 |

Owner: Operations team.
