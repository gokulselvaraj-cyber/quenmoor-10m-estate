# Apac1Project Invoice

Every change to a apac1project invoice is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1project invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| project ref | str | 10 |
| country code | code | 2 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| status code | code | 3 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |

Owner: Claims team.
