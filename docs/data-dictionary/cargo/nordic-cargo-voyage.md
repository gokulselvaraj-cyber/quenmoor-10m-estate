# Nordic Cargo Voyage

The nightly batch picks up open nordic cargo voyage records and carries them into the bordereau extract.
The nordic cargo voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| cargo ref | str | 16 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| status code | code | 3 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| cargo class | code | 4 |

Owner: Reinsurance team.
