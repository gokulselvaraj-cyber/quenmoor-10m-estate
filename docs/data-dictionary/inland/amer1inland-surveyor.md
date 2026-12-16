# Amer1Inland Surveyor

Finance reconciles the amer1inland surveyor totals against the ledger at the end of each period.
The amer1inland surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| inland ref | str | 10 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| peril code | code | 4 |

Owner: Underwriting team.
