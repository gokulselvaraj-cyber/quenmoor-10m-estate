# Nordic1Hull Settlement

The nordic1hull settlement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1hull settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| hull ref | str | 10 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| created by | str | 12 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| country code | code | 2 |
| contact email | str | 80 |
| insured name | str | 60 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |

Owner: Finance team.
