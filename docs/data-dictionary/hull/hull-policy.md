# Hull Policy

Every change to a hull policy is written to the audit table with the user id and a timestamp.
Every change to a hull policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| hull ref | str | 12 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| line count | int | 5 |
| broker ref | str | 14 |

Owner: Operations team.
