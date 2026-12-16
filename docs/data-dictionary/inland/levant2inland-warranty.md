# Levant2Inland Warranty

The nightly batch picks up open levant2inland warranty records and carries them into the bordereau extract.
The levant2inland warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| inland ref | str | 12 |
| expiry date | date | 8 |
| contact email | str | 80 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| created by | str | 12 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |

Owner: Finance team.
