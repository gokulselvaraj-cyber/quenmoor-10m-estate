# Offshore Adjuster

The nightly batch picks up open offshore adjuster records and carries them into the bordereau extract.
Finance reconciles the offshore adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| offshore ref | str | 10 |
| approved flag | bool | 1 |
| container count | int | 5 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| priority | int | 3 |
| contact email | str | 80 |

Owner: Finance team.
