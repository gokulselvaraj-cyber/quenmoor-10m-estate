# Amer1Marine Binder

The amer1marine binder is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1marine binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| marine ref | str | 16 |
| sum insured | dec | 15 |
| container count | int | 5 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| status code | code | 3 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| settlement date | date | 8 |

Owner: Finance team.
