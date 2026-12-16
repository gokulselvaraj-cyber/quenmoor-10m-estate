# Nordic1Hull Condition

The nightly batch picks up open nordic1hull condition records and carries them into the bordereau extract.
Finance reconciles the nordic1hull condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| hull ref | str | 12 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| peril code | code | 4 |

Owner: Operations team.
