# Baltic Hull Reserve

Every change to a baltic hull reserve is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic hull reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| hull ref | str | 16 |
| insured name | str | 60 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
