# Nordic1Marine Document

Every change to a nordic1marine document is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1marine document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| marine ref | str | 16 |
| tax amount | dec | 13 |
| priority | int | 3 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| vessel name | str | 40 |

Owner: Claims team.
