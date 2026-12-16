# Apac Liability Reserve

The apac liability reserve is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac liability reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| liability ref | str | 12 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| expiry date | date | 8 |
| container count | int | 5 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| line count | int | 5 |
| created by | str | 12 |
| insured name | str | 60 |
| settlement date | date | 8 |
| created ts | ts | 26 |

Owner: Claims team.
