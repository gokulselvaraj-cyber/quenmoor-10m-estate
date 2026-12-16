# Apac Marine Payment

The apac marine payment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac marine payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| marine ref | str | 10 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| container count | int | 5 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
