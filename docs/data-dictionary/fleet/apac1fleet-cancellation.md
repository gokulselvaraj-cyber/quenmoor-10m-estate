# Apac1Fleet Cancellation

Every change to a apac1fleet cancellation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1fleet cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| fleet ref | str | 10 |
| currency code | code | 3 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| container count | int | 5 |
| created by | str | 12 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| insured name | str | 60 |

Owner: Underwriting team.
