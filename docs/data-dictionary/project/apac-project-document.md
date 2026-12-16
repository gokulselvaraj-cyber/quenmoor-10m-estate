# Apac Project Document

Underwriting authority limits apply to the apac project document; amounts above the limit go to a referral queue.
Every change to a apac project document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| project ref | str | 16 |
| quantity | int | 9 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| remarks | str | 120 |

Owner: Claims team.
