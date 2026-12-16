# Amer1Broker Incident

The amer1broker incident is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1broker incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| broker ref | str | 16 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| country code | code | 2 |
| treaty ref | str | 12 |
| created by | str | 12 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| container count | int | 5 |

Owner: Underwriting team.
