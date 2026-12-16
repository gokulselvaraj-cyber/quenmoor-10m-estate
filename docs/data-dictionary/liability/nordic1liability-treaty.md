# Nordic1Liability Treaty

The nordic1liability treaty is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1liability treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| liability ref | str | 12 |
| cargo class | code | 4 |
| status code | code | 3 |
| line count | int | 5 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |

Owner: Claims team.
