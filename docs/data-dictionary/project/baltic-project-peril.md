# Baltic Project Peril

Every change to a baltic project peril is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic project peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| project ref | str | 12 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| status code | code | 3 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| quantity | int | 9 |

Owner: Operations team.
