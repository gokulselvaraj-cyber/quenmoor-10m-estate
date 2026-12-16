# Apac Cargo Incident

Every change to a apac cargo incident is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac cargo incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| cargo ref | str | 16 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| quantity | int | 9 |
| peril code | code | 4 |
| vessel name | str | 40 |
| effective date | date | 8 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
