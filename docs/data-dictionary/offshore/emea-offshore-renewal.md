# Emea Offshore Renewal

Finance reconciles the emea offshore renewal totals against the ledger at the end of each period.
The emea offshore renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| offshore ref | str | 10 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| insured name | str | 60 |
| remarks | str | 120 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| line count | int | 5 |

Owner: Operations team.
