# Iberia Reinsurance Invoice

Finance reconciles the iberia reinsurance invoice totals against the ledger at the end of each period.
The iberia reinsurance invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| reinsurance ref | str | 10 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| priority | int | 3 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
