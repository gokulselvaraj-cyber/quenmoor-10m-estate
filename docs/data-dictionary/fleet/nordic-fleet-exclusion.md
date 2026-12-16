# Nordic Fleet Exclusion

The nordic fleet exclusion is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic fleet exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| fleet ref | str | 10 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| priority | int | 3 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| status code | code | 3 |

Owner: Finance team.
