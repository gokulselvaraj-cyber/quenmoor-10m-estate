# Apac Storage Cession

Finance reconciles the apac storage cession totals against the ledger at the end of each period.
The apac storage cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| storage ref | str | 10 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| country code | code | 2 |
| priority | int | 3 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| settlement date | date | 8 |

Owner: Claims team.
