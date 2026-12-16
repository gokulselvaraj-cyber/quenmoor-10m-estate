# Iberia1Reinsurance Settlement

Every change to a iberia1reinsurance settlement is written to the audit table with the user id and a timestamp.
The iberia1reinsurance settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| reinsurance ref | str | 12 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| country code | code | 2 |
| effective date | date | 8 |
| peril code | code | 4 |

Owner: Finance team.
