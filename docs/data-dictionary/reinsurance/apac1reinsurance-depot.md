# Apac1Reinsurance Depot

The apac1reinsurance depot is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1reinsurance depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| reinsurance ref | str | 12 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| vessel name | str | 40 |
| remarks | str | 120 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| container count | int | 5 |
| tax amount | dec | 13 |
| peril code | code | 4 |

Owner: Reinsurance team.
