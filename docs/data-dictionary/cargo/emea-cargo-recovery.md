# Emea Cargo Recovery

The emea cargo recovery is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea cargo recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| cargo ref | str | 10 |
| created by | str | 12 |
| net amount | dec | 15 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| voyage ref | str | 16 |

Owner: Finance team.
