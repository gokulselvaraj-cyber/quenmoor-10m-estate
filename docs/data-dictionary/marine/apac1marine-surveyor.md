# Apac1Marine Surveyor

The apac1marine surveyor is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1marine surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| marine ref | str | 16 |
| peril code | code | 4 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| vessel name | str | 40 |

Owner: Finance team.
