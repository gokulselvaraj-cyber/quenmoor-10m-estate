# Levant2Transit Currency

The levant2transit currency is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2transit currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| transit ref | str | 10 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| remarks | str | 120 |
| insured name | str | 60 |
| peril code | code | 4 |

Owner: Finance team.
