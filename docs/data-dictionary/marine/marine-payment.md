# Marine Payment

The marine payment is created when the broker binds cover and is closed once the final settlement is posted.
The marine payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| marine ref | str | 10 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| status code | code | 3 |
| line count | int | 5 |
| cargo class | code | 4 |
| updated ts | ts | 26 |

Owner: Underwriting team.
