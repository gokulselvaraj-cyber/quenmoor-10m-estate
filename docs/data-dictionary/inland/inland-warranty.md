# Inland Warranty

Finance reconciles the inland warranty totals against the ledger at the end of each period.
The nightly batch picks up open inland warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| inland ref | str | 12 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| line count | int | 5 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| priority | int | 3 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| deductible amount | dec | 15 |

Owner: Claims team.
