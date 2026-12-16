# Nordic1Storage Voyage

The nordic1storage voyage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1storage voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| storage ref | str | 16 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| quantity | int | 9 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Finance team.
