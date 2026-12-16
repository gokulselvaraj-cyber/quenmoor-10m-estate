# Levant Liability Inspection

Finance reconciles the levant liability inspection totals against the ledger at the end of each period.
The nightly batch picks up open levant liability inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| liability ref | str | 10 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| line count | int | 5 |
| created by | str | 12 |

Owner: Finance team.
