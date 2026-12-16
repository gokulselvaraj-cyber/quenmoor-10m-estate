# Emea1Cargo Document

Underwriting authority limits apply to the emea1cargo document; amounts above the limit go to a referral queue.
Every change to a emea1cargo document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| cargo ref | str | 16 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| container count | int | 5 |
| priority | int | 3 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| broker ref | str | 14 |

Owner: Operations team.
