# Apac Hull Deductible

Finance reconciles the apac hull deductible totals against the ledger at the end of each period.
The nightly batch picks up open apac hull deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| hull ref | str | 16 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| peril code | code | 4 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
