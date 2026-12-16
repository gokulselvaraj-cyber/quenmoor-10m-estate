# Baltic1Liability Coverage

Every change to a baltic1liability coverage is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1liability coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| liability ref | str | 16 |
| gross amount | dec | 15 |
| created by | str | 12 |
| port of discharge | str | 5 |
| container count | int | 5 |
| country code | code | 2 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| broker ref | str | 14 |

Owner: Finance team.
