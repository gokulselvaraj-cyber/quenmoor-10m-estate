# Apac1Hull Lineslip

Every change to a apac1hull lineslip is written to the audit table with the user id and a timestamp.
Every change to a apac1hull lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| hull ref | str | 12 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| quantity | int | 9 |

Owner: Claims team.
