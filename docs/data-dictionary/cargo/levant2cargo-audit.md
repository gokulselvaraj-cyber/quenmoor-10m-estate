# Levant2Cargo Audit

Finance reconciles the levant2cargo audit totals against the ledger at the end of each period.
Every change to a levant2cargo audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| cargo ref | str | 10 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| priority | int | 3 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| vessel name | str | 40 |

Owner: Finance team.
