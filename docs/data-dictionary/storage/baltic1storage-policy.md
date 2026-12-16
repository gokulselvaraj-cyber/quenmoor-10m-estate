# Baltic1Storage Policy

The baltic1storage policy is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1storage policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| storage ref | str | 16 |
| created by | str | 12 |
| contact email | str | 80 |
| country code | code | 2 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| priority | int | 3 |
| line count | int | 5 |
| insured name | str | 60 |
| currency code | code | 3 |
| cargo class | code | 4 |
| port of discharge | str | 5 |

Owner: Claims team.
