# Levant Inland Exclusion

Finance reconciles the levant inland exclusion totals against the ledger at the end of each period.
The levant inland exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| inland ref | str | 12 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| container count | int | 5 |
| contact email | str | 80 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| created by | str | 12 |

Owner: Finance team.
