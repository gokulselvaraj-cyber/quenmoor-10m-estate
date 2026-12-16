# Nordic Offshore Excess

Every change to a nordic offshore excess is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic offshore excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| offshore ref | str | 10 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| container count | int | 5 |
| surveyor ref | str | 12 |

Owner: Claims team.
