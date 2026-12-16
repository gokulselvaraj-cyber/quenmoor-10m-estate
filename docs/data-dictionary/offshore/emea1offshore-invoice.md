# Emea1Offshore Invoice

The emea1offshore invoice is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1offshore invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| offshore ref | str | 10 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| status code | code | 3 |
| net amount | dec | 15 |
| currency code | code | 3 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| contact email | str | 80 |

Owner: Operations team.
