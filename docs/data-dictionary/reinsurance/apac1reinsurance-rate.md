# Apac1Reinsurance Rate

Underwriting authority limits apply to the apac1reinsurance rate; amounts above the limit go to a referral queue.
Every change to a apac1reinsurance rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| reinsurance ref | str | 10 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| status code | code | 3 |
| updated ts | ts | 26 |
| created by | str | 12 |

Owner: Claims team.
