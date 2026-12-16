# Iberia Hull Manifest

Underwriting authority limits apply to the iberia hull manifest; amounts above the limit go to a referral queue.
Every change to a iberia hull manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| hull ref | str | 16 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| status code | code | 3 |
| effective date | date | 8 |
| created by | str | 12 |
| cargo class | code | 4 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| quantity | int | 9 |

Owner: Underwriting team.
