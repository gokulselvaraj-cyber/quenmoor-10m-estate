# Baltic1Liability Deductible

The nightly batch picks up open baltic1liability deductible records and carries them into the bordereau extract.
Every change to a baltic1liability deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| liability ref | str | 10 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| port of loading | str | 5 |
| created by | str | 12 |
| voyage ref | str | 16 |

Owner: Claims team.
