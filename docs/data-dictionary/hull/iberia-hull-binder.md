# Iberia Hull Binder

The iberia hull binder is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia hull binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| hull ref | str | 16 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| status code | code | 3 |
| remarks | str | 120 |

Owner: Underwriting team.
