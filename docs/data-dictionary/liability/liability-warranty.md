# Liability Warranty

The nightly batch picks up open liability warranty records and carries them into the bordereau extract.
The liability warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| liability ref | str | 12 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |

Owner: Finance team.
