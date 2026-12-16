# Iberia1Cargo Binder

Underwriting authority limits apply to the iberia1cargo binder; amounts above the limit go to a referral queue.
Every change to a iberia1cargo binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| cargo ref | str | 10 |
| effective date | date | 8 |
| created by | str | 12 |
| country code | code | 2 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| insured name | str | 60 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |

Owner: Claims team.
