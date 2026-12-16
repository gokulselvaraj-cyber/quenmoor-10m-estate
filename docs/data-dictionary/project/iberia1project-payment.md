# Iberia1Project Payment

Every change to a iberia1project payment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1project payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| project ref | str | 10 |
| line count | int | 5 |
| broker ref | str | 14 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| created by | str | 12 |

Owner: Reinsurance team.
