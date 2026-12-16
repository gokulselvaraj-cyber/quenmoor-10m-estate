# Apac1Storage Clause

The nightly batch picks up open apac1storage clause records and carries them into the bordereau extract.
Finance reconciles the apac1storage clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| storage ref | str | 10 |
| currency code | code | 3 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| country code | code | 2 |
| net amount | dec | 15 |
| contact email | str | 80 |

Owner: Underwriting team.
