# Emea Liability Quote

The emea liability quote is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea liability quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| liability ref | str | 12 |
| approved flag | bool | 1 |
| container count | int | 5 |
| priority | int | 3 |
| broker ref | str | 14 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |

Owner: Finance team.
