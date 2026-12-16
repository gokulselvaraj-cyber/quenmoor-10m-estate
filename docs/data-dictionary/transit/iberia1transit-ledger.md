# Iberia1Transit Ledger

Finance reconciles the iberia1transit ledger totals against the ledger at the end of each period.
The iberia1transit ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| transit ref | str | 12 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| broker ref | str | 14 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
