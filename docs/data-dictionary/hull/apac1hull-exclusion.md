# Apac1Hull Exclusion

The apac1hull exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1hull exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| hull ref | str | 12 |
| approved flag | bool | 1 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| effective date | date | 8 |
| remarks | str | 120 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
