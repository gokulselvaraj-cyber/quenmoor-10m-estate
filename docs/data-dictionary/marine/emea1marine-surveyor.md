# Emea1Marine Surveyor

The emea1marine surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1marine surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| marine ref | str | 16 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| gross amount | dec | 15 |

Owner: Finance team.
