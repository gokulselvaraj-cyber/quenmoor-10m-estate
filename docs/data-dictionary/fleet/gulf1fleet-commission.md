# Gulf1Fleet Commission

Finance reconciles the gulf1fleet commission totals against the ledger at the end of each period.
Every change to a gulf1fleet commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| fleet ref | str | 10 |
| insured name | str | 60 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| tax amount | dec | 13 |

Owner: Claims team.
