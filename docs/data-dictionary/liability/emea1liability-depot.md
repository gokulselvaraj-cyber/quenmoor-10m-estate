# Emea1Liability Depot

The emea1liability depot is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1liability depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| liability ref | str | 12 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |

Owner: Operations team.
