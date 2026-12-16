# Nordic1Inland Manifest

The nordic1inland manifest is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1inland manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| inland ref | str | 12 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| quantity | int | 9 |

Owner: Underwriting team.
