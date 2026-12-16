# Iberia1Marine Premium

Underwriting authority limits apply to the iberia1marine premium; amounts above the limit go to a referral queue.
Every change to a iberia1marine premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| marine ref | str | 16 |
| effective date | date | 8 |
| net amount | dec | 15 |
| status code | code | 3 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| container count | int | 5 |
| tax amount | dec | 13 |
| contact email | str | 80 |

Owner: Claims team.
