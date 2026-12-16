# Nordic1Fleet Treaty

Every change to a nordic1fleet treaty is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1fleet treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| fleet ref | str | 12 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| line count | int | 5 |
| port of discharge | str | 5 |

Owner: Claims team.
