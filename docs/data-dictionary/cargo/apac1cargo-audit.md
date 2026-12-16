# Apac1Cargo Audit

The nightly batch picks up open apac1cargo audit records and carries them into the bordereau extract.
Every change to a apac1cargo audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| cargo ref | str | 10 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| contact email | str | 80 |
| port of loading | str | 5 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| priority | int | 3 |

Owner: Claims team.
