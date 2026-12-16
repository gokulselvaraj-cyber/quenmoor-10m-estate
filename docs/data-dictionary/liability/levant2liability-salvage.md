# Levant2Liability Salvage

Finance reconciles the levant2liability salvage totals against the ledger at the end of each period.
The levant2liability salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| liability ref | str | 10 |
| remarks | str | 120 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| country code | code | 2 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |

Owner: Finance team.
