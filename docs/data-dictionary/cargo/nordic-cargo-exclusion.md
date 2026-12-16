# Nordic Cargo Exclusion

Every change to a nordic cargo exclusion is written to the audit table with the user id and a timestamp.
Every change to a nordic cargo exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| cargo ref | str | 10 |
| priority | int | 3 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| insured name | str | 60 |

Owner: Operations team.
