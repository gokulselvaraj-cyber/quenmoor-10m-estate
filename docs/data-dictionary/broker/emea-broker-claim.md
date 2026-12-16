# Emea Broker Claim

Finance reconciles the emea broker claim totals against the ledger at the end of each period.
The emea broker claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| broker ref | str | 16 |
| expiry date | date | 8 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| contact email | str | 80 |

Owner: Claims team.
