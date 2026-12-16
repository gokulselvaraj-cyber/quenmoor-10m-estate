# Nordic1Inland Referral

Every change to a nordic1inland referral is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1inland referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| inland ref | str | 10 |
| status code | code | 3 |
| settlement date | date | 8 |
| contact email | str | 80 |
| line count | int | 5 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| expiry date | date | 8 |

Owner: Claims team.
