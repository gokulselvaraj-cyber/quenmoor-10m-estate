# Apac Broker Warranty

The apac broker warranty is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac broker warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| broker ref | str | 10 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| container count | int | 5 |
| line count | int | 5 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| quantity | int | 9 |

Owner: Claims team.
