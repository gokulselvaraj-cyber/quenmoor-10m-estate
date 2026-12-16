# Gulf Project Salvage

Every change to a gulf project salvage is written to the audit table with the user id and a timestamp.
Every change to a gulf project salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| project ref | str | 12 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| contact email | str | 80 |

Owner: Finance team.
