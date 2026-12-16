# Iberia1Fleet Binder

The nightly batch picks up open iberia1fleet binder records and carries them into the bordereau extract.
Every change to a iberia1fleet binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| fleet ref | str | 10 |
| line count | int | 5 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| priority | int | 3 |
| created by | str | 12 |

Owner: Claims team.
