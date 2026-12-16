# Gulf1Offshore Lineslip

Finance reconciles the gulf1offshore lineslip totals against the ledger at the end of each period.
The nightly batch picks up open gulf1offshore lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| offshore ref | str | 16 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| quantity | int | 9 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| country code | code | 2 |
| expiry date | date | 8 |
| line count | int | 5 |

Owner: Claims team.
