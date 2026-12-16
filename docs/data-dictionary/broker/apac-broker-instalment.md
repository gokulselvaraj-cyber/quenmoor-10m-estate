# Apac Broker Instalment

Finance reconciles the apac broker instalment totals against the ledger at the end of each period.
The apac broker instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| broker ref | str | 12 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| currency code | code | 3 |
| remarks | str | 120 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| container count | int | 5 |
| port of loading | str | 5 |

Owner: Claims team.
