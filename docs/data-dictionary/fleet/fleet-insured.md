# Fleet Insured

Finance reconciles the fleet insured totals against the ledger at the end of each period.
Every change to a fleet insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| fleet ref | str | 16 |
| created by | str | 12 |
| container count | int | 5 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Operations team.
