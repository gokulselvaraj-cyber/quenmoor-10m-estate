# Amer Fleet Depot

The amer fleet depot is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer fleet depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| fleet ref | str | 10 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| cargo class | code | 4 |
| priority | int | 3 |
| created by | str | 12 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| expiry date | date | 8 |

Owner: Finance team.
