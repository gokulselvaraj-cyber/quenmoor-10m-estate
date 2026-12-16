# Amer Offshore Endorsement

The nightly batch picks up open amer offshore endorsement records and carries them into the bordereau extract.
The amer offshore endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| offshore ref | str | 12 |
| priority | int | 3 |
| peril code | code | 4 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| status code | code | 3 |
| quantity | int | 9 |
| contact email | str | 80 |

Owner: Finance team.
