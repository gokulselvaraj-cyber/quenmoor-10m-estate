# Iberia1Offshore Insured

The nightly batch picks up open iberia1offshore insured records and carries them into the bordereau extract.
Every change to a iberia1offshore insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| offshore ref | str | 16 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| remarks | str | 120 |
| created by | str | 12 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Operations team.
