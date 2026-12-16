# Apac1Cargo Route

Underwriting authority limits apply to the apac1cargo route; amounts above the limit go to a referral queue.
Every change to a apac1cargo route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| cargo ref | str | 10 |
| broker ref | str | 14 |
| priority | int | 3 |
| container count | int | 5 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| country code | code | 2 |

Owner: Reinsurance team.
