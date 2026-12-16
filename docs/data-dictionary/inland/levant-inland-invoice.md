# Levant Inland Invoice

Finance reconciles the levant inland invoice totals against the ledger at the end of each period.
The nightly batch picks up open levant inland invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| inland ref | str | 12 |
| rate pct | dec | 7 |
| priority | int | 3 |
| contact email | str | 80 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |

Owner: Finance team.
