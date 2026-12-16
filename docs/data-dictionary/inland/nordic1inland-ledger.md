# Nordic1Inland Ledger

Finance reconciles the nordic1inland ledger totals against the ledger at the end of each period.
Every change to a nordic1inland ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| inland ref | str | 16 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| container count | int | 5 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| priority | int | 3 |
| net amount | dec | 15 |
| line count | int | 5 |
| created by | str | 12 |
| contact email | str | 80 |

Owner: Finance team.
