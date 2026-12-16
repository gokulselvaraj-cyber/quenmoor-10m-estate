# Emea2Inland Bordereau

The nightly batch picks up open emea2inland bordereau records and carries them into the bordereau extract.
Finance reconciles the emea2inland bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| inland ref | str | 12 |
| currency code | code | 3 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| cargo class | code | 4 |

Owner: Finance team.
