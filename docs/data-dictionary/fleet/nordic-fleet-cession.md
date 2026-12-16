# Nordic Fleet Cession

The nordic fleet cession is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic fleet cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| fleet ref | str | 10 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| line count | int | 5 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| broker ref | str | 14 |
| lien flag | bool | 1 |

Owner: Claims team.
