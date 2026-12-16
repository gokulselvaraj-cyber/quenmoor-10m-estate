# Nordic1Reinsurance Journal

The nordic1reinsurance journal is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1reinsurance journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| reinsurance ref | str | 12 |
| priority | int | 3 |
| status code | code | 3 |
| container count | int | 5 |
| port of loading | str | 5 |
| country code | code | 2 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| effective date | date | 8 |

Owner: Reinsurance team.
