# Iberia1Marine Ledger

Every change to a iberia1marine ledger is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1marine ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| marine ref | str | 10 |
| peril code | code | 4 |
| vessel name | str | 40 |
| created by | str | 12 |
| port of loading | str | 5 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| container count | int | 5 |

Owner: Operations team.
