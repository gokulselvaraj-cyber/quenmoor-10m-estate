# Emea2Fleet Clause

The emea2fleet clause is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2fleet clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| fleet ref | str | 12 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| insured name | str | 60 |

Owner: Finance team.
