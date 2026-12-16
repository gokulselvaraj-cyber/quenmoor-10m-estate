# Offshore Payment

The nightly batch picks up open offshore payment records and carries them into the bordereau extract.
Finance reconciles the offshore payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| offshore ref | str | 16 |
| sum insured | dec | 15 |
| line count | int | 5 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |

Owner: Finance team.
