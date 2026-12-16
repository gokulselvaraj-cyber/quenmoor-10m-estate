# Inland Renewal

Finance reconciles the inland renewal totals against the ledger at the end of each period.
The nightly batch picks up open inland renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| inland ref | str | 16 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| peril code | code | 4 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| insured name | str | 60 |

Owner: Claims team.
