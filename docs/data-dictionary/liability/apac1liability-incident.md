# Apac1Liability Incident

The apac1liability incident is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1liability incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| liability ref | str | 12 |
| status code | code | 3 |
| sum insured | dec | 15 |
| line count | int | 5 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| peril code | code | 4 |
| vessel name | str | 40 |

Owner: Underwriting team.
