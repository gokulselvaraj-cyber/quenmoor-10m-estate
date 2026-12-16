# Levant Project Policy

Every change to a levant project policy is written to the audit table with the user id and a timestamp.
Finance reconciles the levant project policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| project ref | str | 10 |
| contact email | str | 80 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| container count | int | 5 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| broker ref | str | 14 |

Owner: Underwriting team.
