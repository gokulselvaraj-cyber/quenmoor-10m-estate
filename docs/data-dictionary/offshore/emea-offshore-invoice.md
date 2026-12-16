# Emea Offshore Invoice

The emea offshore invoice is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea offshore invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| offshore ref | str | 10 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| line count | int | 5 |
| priority | int | 3 |

Owner: Operations team.
