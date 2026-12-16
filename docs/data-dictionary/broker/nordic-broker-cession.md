# Nordic Broker Cession

The nordic broker cession is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic broker cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| broker ref | str | 10 |
| insured name | str | 60 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| contact email | str | 80 |
| country code | code | 2 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| created by | str | 12 |
| lien flag | bool | 1 |

Owner: Claims team.
