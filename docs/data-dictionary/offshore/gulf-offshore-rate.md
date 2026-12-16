# Gulf Offshore Rate

The gulf offshore rate is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf offshore rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| offshore ref | str | 12 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |

Owner: Claims team.
