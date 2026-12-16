# Gulf1Offshore Coverage

Every change to a gulf1offshore coverage is written to the audit table with the user id and a timestamp.
Every change to a gulf1offshore coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| offshore ref | str | 12 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| effective date | date | 8 |
| cargo class | code | 4 |

Owner: Finance team.
