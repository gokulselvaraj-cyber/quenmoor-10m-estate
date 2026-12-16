# Nordic Liability Container

The nightly batch picks up open nordic liability container records and carries them into the bordereau extract.
The nordic liability container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| liability ref | str | 16 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |

Owner: Claims team.
