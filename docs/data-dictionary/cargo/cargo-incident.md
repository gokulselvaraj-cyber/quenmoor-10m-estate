# Cargo Incident

Underwriting authority limits apply to the cargo incident; amounts above the limit go to a referral queue.
The nightly batch picks up open cargo incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| cargo ref | str | 16 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| insured name | str | 60 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| created by | str | 12 |

Owner: Claims team.
