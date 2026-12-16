# Baltic1Reinsurance Limit

Finance reconciles the baltic1reinsurance limit totals against the ledger at the end of each period.
The baltic1reinsurance limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| reinsurance ref | str | 10 |
| status code | code | 3 |
| created by | str | 12 |
| contact email | str | 80 |
| net amount | dec | 15 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| effective date | date | 8 |

Owner: Underwriting team.
