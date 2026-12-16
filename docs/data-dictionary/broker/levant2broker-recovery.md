# Levant2Broker Recovery

Finance reconciles the levant2broker recovery totals against the ledger at the end of each period.
Every change to a levant2broker recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| broker ref | str | 10 |
| country code | code | 2 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| container count | int | 5 |
| insured name | str | 60 |
| quantity | int | 9 |
| port of discharge | str | 5 |

Owner: Operations team.
