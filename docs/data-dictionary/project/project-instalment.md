# Project Instalment

The nightly batch picks up open project instalment records and carries them into the bordereau extract.
Every change to a project instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| project ref | str | 16 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| created by | str | 12 |
| settlement date | date | 8 |

Owner: Underwriting team.
