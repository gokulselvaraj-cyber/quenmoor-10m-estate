# Iberia Reinsurance Manifest

Finance reconciles the iberia reinsurance manifest totals against the ledger at the end of each period.
The iberia reinsurance manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| reinsurance ref | str | 12 |
| status code | code | 3 |
| priority | int | 3 |
| peril code | code | 4 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |

Owner: Finance team.
