# Apac1Transit Cession

Every change to a apac1transit cession is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1transit cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| transit ref | str | 16 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| effective date | date | 8 |
| status code | code | 3 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| container count | int | 5 |
| created by | str | 12 |

Owner: Operations team.
