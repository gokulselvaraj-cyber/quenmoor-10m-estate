# Nordic Reinsurance Referral

Finance reconciles the nordic reinsurance referral totals against the ledger at the end of each period.
Every change to a nordic reinsurance referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| reinsurance ref | str | 16 |
| peril code | code | 4 |
| effective date | date | 8 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| container count | int | 5 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| status code | code | 3 |

Owner: Reinsurance team.
