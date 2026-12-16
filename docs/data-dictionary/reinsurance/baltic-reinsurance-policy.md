# Baltic Reinsurance Policy

The baltic reinsurance policy is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic reinsurance policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| reinsurance ref | str | 12 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| created by | str | 12 |
| peril code | code | 4 |
| container count | int | 5 |
| country code | code | 2 |

Owner: Underwriting team.
