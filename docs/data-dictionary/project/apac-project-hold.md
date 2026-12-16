# Apac Project Hold

Every change to a apac project hold is written to the audit table with the user id and a timestamp.
Every change to a apac project hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| project ref | str | 16 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| line count | int | 5 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| country code | code | 2 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| remarks | str | 120 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |

Owner: Finance team.
