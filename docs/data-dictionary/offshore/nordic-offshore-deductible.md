# Nordic Offshore Deductible

Every change to a nordic offshore deductible is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic offshore deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| offshore ref | str | 10 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| settlement date | date | 8 |
| line count | int | 5 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| effective date | date | 8 |

Owner: Operations team.
