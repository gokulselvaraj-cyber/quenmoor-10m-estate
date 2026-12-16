# Levant Hull Limit

Every change to a levant hull limit is written to the audit table with the user id and a timestamp.
Finance reconciles the levant hull limit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| hull ref | str | 12 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| remarks | str | 120 |

Owner: Finance team.
