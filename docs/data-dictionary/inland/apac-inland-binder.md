# Apac Inland Binder

The apac inland binder is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac inland binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| inland ref | str | 12 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| created by | str | 12 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| created ts | ts | 26 |

Owner: Finance team.
