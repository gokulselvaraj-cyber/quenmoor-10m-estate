# Iberia1Transit Referral

Finance reconciles the iberia1transit referral totals against the ledger at the end of each period.
Every change to a iberia1transit referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| transit ref | str | 10 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| settlement date | date | 8 |

Owner: Operations team.
