# Iberia Project Exclusion

Every change to a iberia project exclusion is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia project exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| project ref | str | 16 |
| treaty ref | str | 12 |
| created by | str | 12 |
| settlement date | date | 8 |
| status code | code | 3 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| port of loading | str | 5 |

Owner: Underwriting team.
