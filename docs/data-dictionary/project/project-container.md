# Project Container

The nightly batch picks up open project container records and carries them into the bordereau extract.
Finance reconciles the project container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| project ref | str | 12 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| effective date | date | 8 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| created by | str | 12 |
| remarks | str | 120 |

Owner: Operations team.
