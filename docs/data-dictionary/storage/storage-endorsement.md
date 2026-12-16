# Storage Endorsement

The storage endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the storage endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| storage ref | str | 12 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| priority | int | 3 |

Owner: Reinsurance team.
