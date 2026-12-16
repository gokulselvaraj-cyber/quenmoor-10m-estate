# Apac1Fleet Excess

The nightly batch picks up open apac1fleet excess records and carries them into the bordereau extract.
The apac1fleet excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| fleet ref | str | 10 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| peril code | code | 4 |

Owner: Finance team.
