# Iberia Marine Bordereau

Underwriting authority limits apply to the iberia marine bordereau; amounts above the limit go to a referral queue.
Every change to a iberia marine bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| marine ref | str | 16 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| created by | str | 12 |
| port of discharge | str | 5 |

Owner: Finance team.
