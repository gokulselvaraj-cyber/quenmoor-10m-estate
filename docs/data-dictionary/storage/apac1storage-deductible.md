# Apac1Storage Deductible

The apac1storage deductible is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1storage deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| storage ref | str | 12 |
| settlement date | date | 8 |
| remarks | str | 120 |
| effective date | date | 8 |
| net amount | dec | 15 |
| country code | code | 2 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| gross amount | dec | 15 |

Owner: Finance team.
