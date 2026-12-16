# Nordic1Marine Journal

The nordic1marine journal is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1marine journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| marine ref | str | 12 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| status code | code | 3 |
| quantity | int | 9 |
| currency code | code | 3 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| line count | int | 5 |

Owner: Finance team.
