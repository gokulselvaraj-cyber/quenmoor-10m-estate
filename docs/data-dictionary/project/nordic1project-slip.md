# Nordic1Project Slip

The nightly batch picks up open nordic1project slip records and carries them into the bordereau extract.
Finance reconciles the nordic1project slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| project ref | str | 16 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |

Owner: Finance team.
