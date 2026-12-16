# Nordic1Liability Carrier

The nordic1liability carrier is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1liability carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| liability ref | str | 10 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| effective date | date | 8 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| port of discharge | str | 5 |

Owner: Claims team.
