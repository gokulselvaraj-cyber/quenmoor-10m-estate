# Emea Project Deductible

Every change to a emea project deductible is written to the audit table with the user id and a timestamp.
Every change to a emea project deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| project ref | str | 10 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| currency code | code | 3 |
| updated ts | ts | 26 |

Owner: Finance team.
