# Nordic1Liability Exclusion

The nightly batch picks up open nordic1liability exclusion records and carries them into the bordereau extract.
Finance reconciles the nordic1liability exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| liability ref | str | 16 |
| port of loading | str | 5 |
| quantity | int | 9 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |

Owner: Finance team.
