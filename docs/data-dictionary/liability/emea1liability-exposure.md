# Emea1Liability Exposure

The nightly batch picks up open emea1liability exposure records and carries them into the bordereau extract.
The emea1liability exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| liability ref | str | 12 |
| gross amount | dec | 15 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
