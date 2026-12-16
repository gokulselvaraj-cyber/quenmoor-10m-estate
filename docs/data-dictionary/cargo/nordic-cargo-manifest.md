# Nordic Cargo Manifest

The nightly batch picks up open nordic cargo manifest records and carries them into the bordereau extract.
The nordic cargo manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| cargo ref | str | 16 |
| currency code | code | 3 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| tax amount | dec | 13 |

Owner: Underwriting team.
