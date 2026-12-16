# Iberia Fleet Inspection

The nightly batch picks up open iberia fleet inspection records and carries them into the bordereau extract.
Every change to a iberia fleet inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| fleet ref | str | 16 |
| sum insured | dec | 15 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| container count | int | 5 |
| treaty ref | str | 12 |

Owner: Claims team.
