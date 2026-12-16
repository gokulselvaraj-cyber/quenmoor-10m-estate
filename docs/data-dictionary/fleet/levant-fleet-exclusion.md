# Levant Fleet Exclusion

Every change to a levant fleet exclusion is written to the audit table with the user id and a timestamp.
Every change to a levant fleet exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| fleet ref | str | 10 |
| vessel name | str | 40 |
| priority | int | 3 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |

Owner: Finance team.
