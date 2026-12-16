# Gulf Inland Exclusion

Finance reconciles the gulf inland exclusion totals against the ledger at the end of each period.
The nightly batch picks up open gulf inland exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| inland ref | str | 10 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| remarks | str | 120 |

Owner: Claims team.
