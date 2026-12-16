# Iberia Broker Binder

The iberia broker binder is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia broker binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| broker ref | str | 10 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| line count | int | 5 |
| effective date | date | 8 |
| container count | int | 5 |
| settlement date | date | 8 |
| currency code | code | 3 |
| vessel name | str | 40 |

Owner: Reinsurance team.
