# Apac1Project Audit

Underwriting authority limits apply to the apac1project audit; amounts above the limit go to a referral queue.
Every change to a apac1project audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| project ref | str | 12 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| expiry date | date | 8 |
| insured name | str | 60 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| status code | code | 3 |
| port of discharge | str | 5 |
| quantity | int | 9 |

Owner: Claims team.
