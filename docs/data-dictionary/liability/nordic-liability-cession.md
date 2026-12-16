# Nordic Liability Cession

Finance reconciles the nordic liability cession totals against the ledger at the end of each period.
The nightly batch picks up open nordic liability cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| liability ref | str | 10 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| currency code | code | 3 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| net amount | dec | 15 |

Owner: Claims team.
