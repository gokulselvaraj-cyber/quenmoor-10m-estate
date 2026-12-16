# Apac Liability Inspection

The nightly batch picks up open apac liability inspection records and carries them into the bordereau extract.
The apac liability inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| liability ref | str | 12 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| created ts | ts | 26 |
| status code | code | 3 |
| country code | code | 2 |

Owner: Finance team.
