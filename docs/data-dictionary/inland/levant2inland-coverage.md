# Levant2Inland Coverage

Every change to a levant2inland coverage is written to the audit table with the user id and a timestamp.
Every change to a levant2inland coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| inland ref | str | 10 |
| created by | str | 12 |
| cargo class | code | 4 |
| line count | int | 5 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| remarks | str | 120 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |

Owner: Operations team.
