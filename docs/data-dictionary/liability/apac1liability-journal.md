# Apac1Liability Journal

The apac1liability journal is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1liability journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| liability ref | str | 10 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| priority | int | 3 |

Owner: Finance team.
