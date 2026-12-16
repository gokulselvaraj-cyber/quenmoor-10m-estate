# Emea1Reinsurance Settlement

Finance reconciles the emea1reinsurance settlement totals against the ledger at the end of each period.
The emea1reinsurance settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| reinsurance ref | str | 12 |
| lien flag | bool | 1 |
| status code | code | 3 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| created ts | ts | 26 |

Owner: Reinsurance team.
