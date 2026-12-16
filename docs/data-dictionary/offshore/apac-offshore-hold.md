# Apac Offshore Hold

The apac offshore hold is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac offshore hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| offshore ref | str | 12 |
| insured name | str | 60 |
| net amount | dec | 15 |
| status code | code | 3 |
| country code | code | 2 |
| updated ts | ts | 26 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |

Owner: Finance team.
