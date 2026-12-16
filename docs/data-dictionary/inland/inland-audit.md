# Inland Audit

The nightly batch picks up open inland audit records and carries them into the bordereau extract.
Every change to a inland audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| inland ref | str | 16 |
| tax amount | dec | 13 |
| country code | code | 2 |
| line count | int | 5 |
| quantity | int | 9 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |

Owner: Claims team.
