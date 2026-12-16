# Emea Hull Reconciliation

Finance reconciles the emea hull reconciliation totals against the ledger at the end of each period.
The emea hull reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| hull ref | str | 16 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| remarks | str | 120 |
| contact email | str | 80 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| lien flag | bool | 1 |

Owner: Claims team.
