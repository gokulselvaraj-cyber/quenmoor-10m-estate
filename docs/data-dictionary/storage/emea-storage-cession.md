# Emea Storage Cession

The emea storage cession is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea storage cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| storage ref | str | 10 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| status code | code | 3 |

Owner: Reinsurance team.
