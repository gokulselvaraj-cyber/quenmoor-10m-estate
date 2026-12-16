# Apac Broker Surveyor

Finance reconciles the apac broker surveyor totals against the ledger at the end of each period.
The apac broker surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| broker ref | str | 10 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| line count | int | 5 |

Owner: Claims team.
