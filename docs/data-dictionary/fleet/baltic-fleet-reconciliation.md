# Baltic Fleet Reconciliation

Finance reconciles the baltic fleet reconciliation totals against the ledger at the end of each period.
Every change to a baltic fleet reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| fleet ref | str | 12 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| country code | code | 2 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| remarks | str | 120 |

Owner: Finance team.
