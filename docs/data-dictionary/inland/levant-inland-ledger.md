# Levant Inland Ledger

The nightly batch picks up open levant inland ledger records and carries them into the bordereau extract.
Finance reconciles the levant inland ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| inland ref | str | 12 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| effective date | date | 8 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| vessel name | str | 40 |

Owner: Finance team.
