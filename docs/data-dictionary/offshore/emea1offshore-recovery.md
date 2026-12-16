# Emea1Offshore Recovery

Every change to a emea1offshore recovery is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1offshore recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| offshore ref | str | 12 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| container count | int | 5 |
| broker ref | str | 14 |
| contact email | str | 80 |
| currency code | code | 3 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |

Owner: Operations team.
