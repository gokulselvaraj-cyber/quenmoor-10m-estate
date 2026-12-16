# Gulf1Cargo Premium

The gulf1cargo premium is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1cargo premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| cargo ref | str | 10 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| vessel name | str | 40 |

Owner: Finance team.
