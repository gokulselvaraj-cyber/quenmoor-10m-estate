# Amer1Hull Exclusion

Finance reconciles the amer1hull exclusion totals against the ledger at the end of each period.
The amer1hull exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| hull ref | str | 10 |
| effective date | date | 8 |
| country code | code | 2 |
| gross amount | dec | 15 |
| status code | code | 3 |
| quantity | int | 9 |
| container count | int | 5 |
| cargo class | code | 4 |
| currency code | code | 3 |

Owner: Underwriting team.
