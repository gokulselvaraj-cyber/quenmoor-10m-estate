# Gulf1Marine Reconciliation

Finance reconciles the gulf1marine reconciliation totals against the ledger at the end of each period.
Every change to a gulf1marine reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| marine ref | str | 16 |
| effective date | date | 8 |
| created by | str | 12 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| quantity | int | 9 |
| expiry date | date | 8 |
| status code | code | 3 |
| rate pct | dec | 7 |
| country code | code | 2 |

Owner: Finance team.
