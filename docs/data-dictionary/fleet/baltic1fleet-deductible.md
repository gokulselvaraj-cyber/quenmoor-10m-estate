# Baltic1Fleet Deductible

Every change to a baltic1fleet deductible is written to the audit table with the user id and a timestamp.
Every change to a baltic1fleet deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| fleet ref | str | 16 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Finance team.
