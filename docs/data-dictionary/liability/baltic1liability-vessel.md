# Baltic1Liability Vessel

The baltic1liability vessel is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1liability vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| liability ref | str | 16 |
| lien flag | bool | 1 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Underwriting team.
