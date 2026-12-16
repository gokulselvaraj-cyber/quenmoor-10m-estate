# Apac1Offshore Insured

Underwriting authority limits apply to the apac1offshore insured; amounts above the limit go to a referral queue.
Every change to a apac1offshore insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| offshore ref | str | 12 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| effective date | date | 8 |
| container count | int | 5 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| quantity | int | 9 |
| status code | code | 3 |
| contact email | str | 80 |

Owner: Claims team.
