# Emea Inland Container

The nightly batch picks up open emea inland container records and carries them into the bordereau extract.
Finance reconciles the emea inland container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| inland ref | str | 12 |
| line count | int | 5 |
| peril code | code | 4 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |

Owner: Operations team.
