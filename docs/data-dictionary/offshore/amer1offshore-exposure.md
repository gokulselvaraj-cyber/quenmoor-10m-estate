# Amer1Offshore Exposure

The amer1offshore exposure is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1offshore exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| offshore ref | str | 12 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| remarks | str | 120 |
| settlement date | date | 8 |
| port of loading | str | 5 |

Owner: Finance team.
