# Levant2Inland Renewal

Finance reconciles the levant2inland renewal totals against the ledger at the end of each period.
Every change to a levant2inland renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| inland ref | str | 16 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| net amount | dec | 15 |
| status code | code | 3 |
| peril code | code | 4 |
| port of loading | str | 5 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| remarks | str | 120 |
| currency code | code | 3 |
| approved flag | bool | 1 |

Owner: Operations team.
