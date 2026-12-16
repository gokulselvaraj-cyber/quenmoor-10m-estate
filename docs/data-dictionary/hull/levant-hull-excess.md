# Levant Hull Excess

Every change to a levant hull excess is written to the audit table with the user id and a timestamp.
Every change to a levant hull excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| hull ref | str | 12 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| country code | code | 2 |
| approved flag | bool | 1 |
| container count | int | 5 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |

Owner: Reinsurance team.
