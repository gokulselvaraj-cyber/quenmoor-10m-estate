# Iberia Fleet Warranty

Every change to a iberia fleet warranty is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia fleet warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| fleet ref | str | 10 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| settlement date | date | 8 |

Owner: Reinsurance team.
