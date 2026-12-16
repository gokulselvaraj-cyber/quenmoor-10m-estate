# Iberia1Cargo Statement

Underwriting authority limits apply to the iberia1cargo statement; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1cargo statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| cargo ref | str | 16 |
| vessel name | str | 40 |
| priority | int | 3 |
| effective date | date | 8 |
| quantity | int | 9 |
| remarks | str | 120 |
| settlement date | date | 8 |
| status code | code | 3 |

Owner: Claims team.
