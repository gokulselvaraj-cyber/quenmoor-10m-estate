# Emea1Fleet Warranty

Every change to a emea1fleet warranty is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1fleet warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| fleet ref | str | 16 |
| container count | int | 5 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| created by | str | 12 |

Owner: Finance team.
