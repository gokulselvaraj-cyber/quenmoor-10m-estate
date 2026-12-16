# Apac1Project Warranty

Every change to a apac1project warranty is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1project warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| project ref | str | 16 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| country code | code | 2 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| line count | int | 5 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |

Owner: Finance team.
