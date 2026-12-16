# Amer Project Document

Every change to a amer project document is written to the audit table with the user id and a timestamp.
Every change to a amer project document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| project ref | str | 12 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| effective date | date | 8 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| peril code | code | 4 |
| remarks | str | 120 |

Owner: Finance team.
