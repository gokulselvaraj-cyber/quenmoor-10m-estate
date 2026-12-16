# Baltic1Fleet Limit

Finance reconciles the baltic1fleet limit totals against the ledger at the end of each period.
Every change to a baltic1fleet limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| fleet ref | str | 12 |
| insured name | str | 60 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| country code | code | 2 |

Owner: Operations team.
