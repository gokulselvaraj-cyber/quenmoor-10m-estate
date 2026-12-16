# Apac Hull Coverage

Underwriting authority limits apply to the apac hull coverage; amounts above the limit go to a referral queue.
Every change to a apac hull coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| hull ref | str | 10 |
| contact email | str | 80 |
| insured name | str | 60 |
| container count | int | 5 |
| created by | str | 12 |
| expiry date | date | 8 |
| line count | int | 5 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |

Owner: Claims team.
