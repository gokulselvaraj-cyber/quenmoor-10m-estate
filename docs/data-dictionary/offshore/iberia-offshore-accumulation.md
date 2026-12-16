# Iberia Offshore Accumulation

Finance reconciles the iberia offshore accumulation totals against the ledger at the end of each period.
The iberia offshore accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| offshore ref | str | 12 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| container count | int | 5 |
| currency code | code | 3 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| settlement date | date | 8 |

Owner: Operations team.
