# Baltic Hull Route

Every change to a baltic hull route is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic hull route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| hull ref | str | 12 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| cargo class | code | 4 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| container count | int | 5 |

Owner: Operations team.
