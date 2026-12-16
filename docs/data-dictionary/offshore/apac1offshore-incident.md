# Apac1Offshore Incident

The apac1offshore incident is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1offshore incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| offshore ref | str | 16 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| net amount | dec | 15 |
| created by | str | 12 |
| quantity | int | 9 |
| insured name | str | 60 |
| treaty ref | str | 12 |

Owner: Underwriting team.
