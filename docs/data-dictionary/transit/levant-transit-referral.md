# Levant Transit Referral

Every change to a levant transit referral is written to the audit table with the user id and a timestamp.
Finance reconciles the levant transit referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| transit ref | str | 12 |
| insured name | str | 60 |
| container count | int | 5 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
