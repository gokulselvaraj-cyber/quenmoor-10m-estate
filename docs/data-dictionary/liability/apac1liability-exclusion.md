# Apac1Liability Exclusion

The nightly batch picks up open apac1liability exclusion records and carries them into the bordereau extract.
The apac1liability exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| liability ref | str | 12 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| created by | str | 12 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Finance team.
