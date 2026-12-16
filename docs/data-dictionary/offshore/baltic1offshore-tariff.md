# Baltic1Offshore Tariff

The baltic1offshore tariff is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1offshore tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| offshore ref | str | 10 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| status code | code | 3 |
| container count | int | 5 |
| peril code | code | 4 |
| contact email | str | 80 |
| gross amount | dec | 15 |

Owner: Claims team.
