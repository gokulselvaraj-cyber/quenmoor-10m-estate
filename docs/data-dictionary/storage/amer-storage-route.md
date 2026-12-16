# Amer Storage Route

Every change to a amer storage route is written to the audit table with the user id and a timestamp.
Finance reconciles the amer storage route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| storage ref | str | 10 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| country code | code | 2 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| created by | str | 12 |
| broker ref | str | 14 |
| line count | int | 5 |

Owner: Reinsurance team.
