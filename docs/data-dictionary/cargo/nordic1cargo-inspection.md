# Nordic1Cargo Inspection

Every change to a nordic1cargo inspection is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1cargo inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| cargo ref | str | 10 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| insured name | str | 60 |
| peril code | code | 4 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |

Owner: Claims team.
