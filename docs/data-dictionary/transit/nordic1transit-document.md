# Nordic1Transit Document

Every change to a nordic1transit document is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1transit document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| transit ref | str | 12 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| effective date | date | 8 |
| priority | int | 3 |
| status code | code | 3 |
| contact email | str | 80 |
| remarks | str | 120 |

Owner: Claims team.
