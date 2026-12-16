# Gulf1Inland Allocation

The gulf1inland allocation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1inland allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| inland ref | str | 16 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| created by | str | 12 |
| gross amount | dec | 15 |

Owner: Finance team.
