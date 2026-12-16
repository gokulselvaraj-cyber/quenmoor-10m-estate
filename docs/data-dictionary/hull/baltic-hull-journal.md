# Baltic Hull Journal

The baltic hull journal is created when the broker binds cover and is closed once the final settlement is posted.
The baltic hull journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| hull ref | str | 10 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Underwriting team.
