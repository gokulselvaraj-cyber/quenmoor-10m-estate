# Inland Settlement

Finance reconciles the inland settlement totals against the ledger at the end of each period.
The inland settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| inland ref | str | 12 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| created by | str | 12 |
| container count | int | 5 |
| voyage ref | str | 16 |
| priority | int | 3 |
| broker ref | str | 14 |

Owner: Claims team.
