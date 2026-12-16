# Apac1Cargo Limit

Every change to a apac1cargo limit is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1cargo limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| cargo ref | str | 12 |
| approved flag | bool | 1 |
| container count | int | 5 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| effective date | date | 8 |

Owner: Operations team.
