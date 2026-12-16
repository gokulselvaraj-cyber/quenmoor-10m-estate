# Iberia1Inland Exclusion

Every change to a iberia1inland exclusion is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1inland exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| inland ref | str | 12 |
| priority | int | 3 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| contact email | str | 80 |

Owner: Finance team.
