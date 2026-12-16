# Nordic1Hull Deductible

Underwriting authority limits apply to the nordic1hull deductible; amounts above the limit go to a referral queue.
Every change to a nordic1hull deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| hull ref | str | 12 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| priority | int | 3 |
| line count | int | 5 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| container count | int | 5 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| port of loading | str | 5 |

Owner: Claims team.
