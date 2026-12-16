# Gulf1Fleet Currency

Underwriting authority limits apply to the gulf1fleet currency; amounts above the limit go to a referral queue.
Every change to a gulf1fleet currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| fleet ref | str | 16 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| peril code | code | 4 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
