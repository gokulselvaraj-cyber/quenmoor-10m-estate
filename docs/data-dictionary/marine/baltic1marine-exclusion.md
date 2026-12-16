# Baltic1Marine Exclusion

Every change to a baltic1marine exclusion is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1marine exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| marine ref | str | 10 |
| quantity | int | 9 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| container count | int | 5 |
| created ts | ts | 26 |
| currency code | code | 3 |
| gross amount | dec | 15 |

Owner: Claims team.
