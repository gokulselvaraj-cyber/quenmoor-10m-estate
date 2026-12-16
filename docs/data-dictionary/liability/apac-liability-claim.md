# Apac Liability Claim

The nightly batch picks up open apac liability claim records and carries them into the bordereau extract.
The apac liability claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| liability ref | str | 16 |
| status code | code | 3 |
| contact email | str | 80 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| vessel name | str | 40 |
| currency code | code | 3 |
| reserve amount | dec | 15 |

Owner: Claims team.
