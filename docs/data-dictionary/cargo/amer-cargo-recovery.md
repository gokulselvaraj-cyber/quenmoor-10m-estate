# Amer Cargo Recovery

Every change to a amer cargo recovery is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer cargo recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| cargo ref | str | 10 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| status code | code | 3 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| line count | int | 5 |

Owner: Operations team.
