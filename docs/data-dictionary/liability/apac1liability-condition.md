# Apac1Liability Condition

The nightly batch picks up open apac1liability condition records and carries them into the bordereau extract.
Finance reconciles the apac1liability condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| liability ref | str | 16 |
| country code | code | 2 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| container count | int | 5 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| peril code | code | 4 |

Owner: Claims team.
