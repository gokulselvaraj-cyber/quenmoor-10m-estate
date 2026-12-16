# Nordic Transit Tariff

Every change to a nordic transit tariff is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic transit tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| transit ref | str | 10 |
| remarks | str | 120 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| quantity | int | 9 |
| container count | int | 5 |
| insured name | str | 60 |

Owner: Finance team.
