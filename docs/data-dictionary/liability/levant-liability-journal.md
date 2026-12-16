# Levant Liability Journal

Every change to a levant liability journal is written to the audit table with the user id and a timestamp.
Every change to a levant liability journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| liability ref | str | 16 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| quantity | int | 9 |
| remarks | str | 120 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |

Owner: Finance team.
