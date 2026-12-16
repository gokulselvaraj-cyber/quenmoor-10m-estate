# Amer Inland Rate

The nightly batch picks up open amer inland rate records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer inland rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| inland ref | str | 10 |
| net amount | dec | 15 |
| status code | code | 3 |
| contact email | str | 80 |
| remarks | str | 120 |
| effective date | date | 8 |
| settlement date | date | 8 |
| created ts | ts | 26 |

Owner: Claims team.
