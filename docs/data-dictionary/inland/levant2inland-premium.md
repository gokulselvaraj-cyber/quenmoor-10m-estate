# Levant2Inland Premium

The levant2inland premium is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2inland premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| inland ref | str | 10 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| settlement date | date | 8 |
| currency code | code | 3 |
| insured name | str | 60 |
| expiry date | date | 8 |
| broker ref | str | 14 |

Owner: Underwriting team.
