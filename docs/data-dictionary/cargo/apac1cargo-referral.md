# Apac1Cargo Referral

Every change to a apac1cargo referral is written to the audit table with the user id and a timestamp.
Every change to a apac1cargo referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| cargo ref | str | 12 |
| remarks | str | 120 |
| country code | code | 2 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
