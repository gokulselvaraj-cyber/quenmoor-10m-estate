# Gulf Project Audit

Every change to a gulf project audit is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf project audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| project ref | str | 12 |
| broker ref | str | 14 |
| peril code | code | 4 |
| line count | int | 5 |
| treaty ref | str | 12 |
| country code | code | 2 |
| priority | int | 3 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| insured name | str | 60 |
| created ts | ts | 26 |

Owner: Claims team.
