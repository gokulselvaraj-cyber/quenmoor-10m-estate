# Emea1Cargo Premium

Finance reconciles the emea1cargo premium totals against the ledger at the end of each period.
Every change to a emea1cargo premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| cargo ref | str | 10 |
| port of loading | str | 5 |
| line count | int | 5 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |

Owner: Underwriting team.
