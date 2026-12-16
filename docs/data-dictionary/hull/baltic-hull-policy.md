# Baltic Hull Policy

Every change to a baltic hull policy is written to the audit table with the user id and a timestamp.
Every change to a baltic hull policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| hull ref | str | 10 |
| insured name | str | 60 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| gross weight kg | dec | 11 |

Owner: Finance team.
