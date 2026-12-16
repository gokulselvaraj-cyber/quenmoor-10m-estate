# Baltic1Reinsurance Voyage

Finance reconciles the baltic1reinsurance voyage totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1reinsurance voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| reinsurance ref | str | 12 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| status code | code | 3 |

Owner: Operations team.
