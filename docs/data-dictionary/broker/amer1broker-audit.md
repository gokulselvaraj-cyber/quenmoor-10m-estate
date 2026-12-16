# Amer1Broker Audit

Finance reconciles the amer1broker audit totals against the ledger at the end of each period.
The amer1broker audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| broker ref | str | 16 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| country code | code | 2 |
| currency code | code | 3 |
| priority | int | 3 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
