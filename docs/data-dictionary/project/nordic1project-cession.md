# Nordic1Project Cession

Underwriting authority limits apply to the nordic1project cession; amounts above the limit go to a referral queue.
Every change to a nordic1project cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| project ref | str | 10 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| currency code | code | 3 |
| treaty ref | str | 12 |

Owner: Claims team.
