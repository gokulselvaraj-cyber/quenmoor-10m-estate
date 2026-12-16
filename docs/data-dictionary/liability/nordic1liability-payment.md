# Nordic1Liability Payment

The nordic1liability payment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1liability payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| liability ref | str | 16 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| priority | int | 3 |
| insured name | str | 60 |
| line count | int | 5 |
| created by | str | 12 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |

Owner: Finance team.
