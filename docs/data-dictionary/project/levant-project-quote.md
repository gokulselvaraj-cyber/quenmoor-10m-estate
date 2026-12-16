# Levant Project Quote

Every change to a levant project quote is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant project quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| project ref | str | 16 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| cargo class | code | 4 |

Owner: Claims team.
