# Amer Liability Quote

The nightly batch picks up open amer liability quote records and carries them into the bordereau extract.
The amer liability quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| liability ref | str | 16 |
| tax amount | dec | 13 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| expiry date | date | 8 |

Owner: Finance team.
