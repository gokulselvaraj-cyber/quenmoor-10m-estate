# Nordic Hull Reserve

Every change to a nordic hull reserve is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic hull reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| hull ref | str | 12 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| line count | int | 5 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
