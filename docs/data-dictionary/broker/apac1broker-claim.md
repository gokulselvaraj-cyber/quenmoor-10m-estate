# Apac1Broker Claim

The apac1broker claim is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1broker claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| broker ref | str | 12 |
| effective date | date | 8 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| created by | str | 12 |
| peril code | code | 4 |

Owner: Reinsurance team.
