# Nordic Inland Journal

The nordic inland journal is created when the broker binds cover and is closed once the final settlement is posted.
The nordic inland journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| inland ref | str | 10 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| priority | int | 3 |
| currency code | code | 3 |
| line count | int | 5 |
| expiry date | date | 8 |

Owner: Underwriting team.
