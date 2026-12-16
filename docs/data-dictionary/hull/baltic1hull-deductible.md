# Baltic1Hull Deductible

Underwriting authority limits apply to the baltic1hull deductible; amounts above the limit go to a referral queue.
Every change to a baltic1hull deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| hull ref | str | 16 |
| created by | str | 12 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| quantity | int | 9 |

Owner: Claims team.
