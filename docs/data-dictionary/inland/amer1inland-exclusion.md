# Amer1Inland Exclusion

The amer1inland exclusion is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1inland exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| inland ref | str | 16 |
| status code | code | 3 |
| priority | int | 3 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| container count | int | 5 |
| created ts | ts | 26 |
| sum insured | dec | 15 |

Owner: Finance team.
