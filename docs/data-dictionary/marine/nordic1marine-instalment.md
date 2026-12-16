# Nordic1Marine Instalment

Underwriting authority limits apply to the nordic1marine instalment; amounts above the limit go to a referral queue.
The nordic1marine instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| marine ref | str | 12 |
| status code | code | 3 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| line count | int | 5 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |

Owner: Underwriting team.
