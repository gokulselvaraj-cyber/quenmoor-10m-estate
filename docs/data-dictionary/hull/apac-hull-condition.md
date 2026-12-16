# Apac Hull Condition

Finance reconciles the apac hull condition totals against the ledger at the end of each period.
The nightly batch picks up open apac hull condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| hull ref | str | 16 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| line count | int | 5 |
| lien flag | bool | 1 |
| priority | int | 3 |
| broker ref | str | 14 |

Owner: Finance team.
