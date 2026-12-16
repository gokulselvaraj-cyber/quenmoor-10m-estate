# Apac1Liability Statement

The apac1liability statement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1liability statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| liability ref | str | 12 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| expiry date | date | 8 |
| quantity | int | 9 |
| created by | str | 12 |
| lien flag | bool | 1 |
| container count | int | 5 |
| broker ref | str | 14 |

Owner: Reinsurance team.
