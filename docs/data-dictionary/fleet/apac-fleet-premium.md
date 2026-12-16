# Apac Fleet Premium

The nightly batch picks up open apac fleet premium records and carries them into the bordereau extract.
Finance reconciles the apac fleet premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| fleet ref | str | 12 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| container count | int | 5 |
| broker ref | str | 14 |

Owner: Finance team.
