# Baltic1Hull Route

Every change to a baltic1hull route is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1hull route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| hull ref | str | 10 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| status code | code | 3 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
