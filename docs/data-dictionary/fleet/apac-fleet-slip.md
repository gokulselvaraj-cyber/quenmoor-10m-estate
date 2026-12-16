# Apac Fleet Slip

The nightly batch picks up open apac fleet slip records and carries them into the bordereau extract.
The apac fleet slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| fleet ref | str | 16 |
| net amount | dec | 15 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| status code | code | 3 |

Owner: Finance team.
