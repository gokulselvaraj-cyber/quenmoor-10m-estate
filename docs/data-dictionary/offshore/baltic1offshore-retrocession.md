# Baltic1Offshore Retrocession

Finance reconciles the baltic1offshore retrocession totals against the ledger at the end of each period.
The nightly batch picks up open baltic1offshore retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| offshore ref | str | 16 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| quantity | int | 9 |

Owner: Claims team.
