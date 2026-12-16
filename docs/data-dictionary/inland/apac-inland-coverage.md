# Apac Inland Coverage

Every change to a apac inland coverage is written to the audit table with the user id and a timestamp.
Finance reconciles the apac inland coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| inland ref | str | 16 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| created ts | ts | 26 |

Owner: Finance team.
