# Emea Liability Salvage

The emea liability salvage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea liability salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| liability ref | str | 12 |
| line count | int | 5 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| container count | int | 5 |
| insured name | str | 60 |

Owner: Underwriting team.
