# Iberia Liability Clause

The iberia liability clause is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia liability clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| liability ref | str | 12 |
| container count | int | 5 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| net amount | dec | 15 |
| effective date | date | 8 |
| status code | code | 3 |

Owner: Underwriting team.
