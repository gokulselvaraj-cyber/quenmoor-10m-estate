# Apac1Storage Certificate

Every change to a apac1storage certificate is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1storage certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| storage ref | str | 12 |
| remarks | str | 120 |
| expiry date | date | 8 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| insured name | str | 60 |
| voyage ref | str | 16 |

Owner: Underwriting team.
