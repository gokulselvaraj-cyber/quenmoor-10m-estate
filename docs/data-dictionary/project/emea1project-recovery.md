# Emea1Project Recovery

The emea1project recovery is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1project recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| project ref | str | 16 |
| status code | code | 3 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| voyage ref | str | 16 |

Owner: Claims team.
