# Iberia1Project Cancellation

Every change to a iberia1project cancellation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1project cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| project ref | str | 10 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| container count | int | 5 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
