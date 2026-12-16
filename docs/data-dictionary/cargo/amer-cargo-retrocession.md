# Amer Cargo Retrocession

Every change to a amer cargo retrocession is written to the audit table with the user id and a timestamp.
Finance reconciles the amer cargo retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| cargo ref | str | 12 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| contact email | str | 80 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Finance team.
