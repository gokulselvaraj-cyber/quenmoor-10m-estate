# Nordic Marine Condition

Finance reconciles the nordic marine condition totals against the ledger at the end of each period.
Every change to a nordic marine condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| marine ref | str | 12 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| peril code | code | 4 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| created by | str | 12 |

Owner: Claims team.
