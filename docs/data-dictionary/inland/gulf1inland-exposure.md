# Gulf1Inland Exposure

The gulf1inland exposure is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1inland exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| inland ref | str | 16 |
| priority | int | 3 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| created ts | ts | 26 |
| created by | str | 12 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| lien flag | bool | 1 |

Owner: Finance team.
