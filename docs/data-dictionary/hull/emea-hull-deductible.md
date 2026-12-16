# Emea Hull Deductible

Every change to a emea hull deductible is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea hull deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| hull ref | str | 12 |
| priority | int | 3 |
| expiry date | date | 8 |
| contact email | str | 80 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| container count | int | 5 |
| line count | int | 5 |
| deductible amount | dec | 15 |

Owner: Operations team.
