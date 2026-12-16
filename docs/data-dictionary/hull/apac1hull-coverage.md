# Apac1Hull Coverage

Every change to a apac1hull coverage is written to the audit table with the user id and a timestamp.
Every change to a apac1hull coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| hull ref | str | 12 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| created by | str | 12 |
| priority | int | 3 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |

Owner: Operations team.
