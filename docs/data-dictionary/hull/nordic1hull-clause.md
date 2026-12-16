# Nordic1Hull Clause

Underwriting authority limits apply to the nordic1hull clause; amounts above the limit go to a referral queue.
Every change to a nordic1hull clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| hull ref | str | 12 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| insured name | str | 60 |
| expiry date | date | 8 |
| peril code | code | 4 |
| net amount | dec | 15 |
| effective date | date | 8 |
| priority | int | 3 |
| voyage ref | str | 16 |
| remarks | str | 120 |

Owner: Reinsurance team.
