# Emea1Storage Audit

Every change to a emea1storage audit is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1storage audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| storage ref | str | 12 |
| status code | code | 3 |
| settlement date | date | 8 |
| container count | int | 5 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| remarks | str | 120 |
| priority | int | 3 |
| insured name | str | 60 |

Owner: Operations team.
