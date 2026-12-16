# Iberia1Fleet Deductible

Every change to a iberia1fleet deductible is written to the audit table with the user id and a timestamp.
Every change to a iberia1fleet deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| fleet ref | str | 12 |
| net amount | dec | 15 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |

Owner: Underwriting team.
