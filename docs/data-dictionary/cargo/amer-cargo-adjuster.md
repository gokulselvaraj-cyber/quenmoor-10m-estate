# Amer Cargo Adjuster

The nightly batch picks up open amer cargo adjuster records and carries them into the bordereau extract.
Finance reconciles the amer cargo adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| cargo ref | str | 10 |
| remarks | str | 120 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| vessel name | str | 40 |
| expiry date | date | 8 |

Owner: Finance team.
