# Nordic1Hull Bordereau

Finance reconciles the nordic1hull bordereau totals against the ledger at the end of each period.
Every change to a nordic1hull bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| hull ref | str | 12 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| remarks | str | 120 |
| line count | int | 5 |
| net amount | dec | 15 |
| container count | int | 5 |
| rate pct | dec | 7 |
| expiry date | date | 8 |

Owner: Claims team.
