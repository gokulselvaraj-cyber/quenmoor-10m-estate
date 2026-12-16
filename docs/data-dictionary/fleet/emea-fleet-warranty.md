# Emea Fleet Warranty

Every change to a emea fleet warranty is written to the audit table with the user id and a timestamp.
Finance reconciles the emea fleet warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| fleet ref | str | 10 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| container count | int | 5 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| line count | int | 5 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| peril code | code | 4 |

Owner: Operations team.
