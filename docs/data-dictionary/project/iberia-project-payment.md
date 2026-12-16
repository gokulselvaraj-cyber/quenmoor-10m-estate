# Iberia Project Payment

The nightly batch picks up open iberia project payment records and carries them into the bordereau extract.
Finance reconciles the iberia project payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| project ref | str | 12 |
| status code | code | 3 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| line count | int | 5 |
| remarks | str | 120 |
| cargo class | code | 4 |

Owner: Finance team.
